param(
    [int]$Porta = 18080,
    [int]$AtrasoEmMilissegundos = 60
)

$ErrorActionPreference = 'Stop'
$codificacao = [System.Text.Encoding]::UTF8
$ouvinte = [System.Net.Sockets.TcpListener]::new([System.Net.IPAddress]::Loopback, $Porta)
$ouvinte.Start()
Write-Host "Servidor simulado ouvindo em http://127.0.0.1:$Porta/v1 (Ctrl+C para encerrar)"

function Ler-CorpoDaRequisicao($fluxo) {
    $buffer = New-Object byte[] 8192
    $memoria = New-Object System.IO.MemoryStream
    $fimCabecalho = -1
    $inicioCorpo = -1
    $tamanhoCorpo = 0
    while ($true) {
        $lidos = $fluxo.Read($buffer, 0, $buffer.Length)
        if ($lidos -le 0) { break }
        $memoria.Write($buffer, 0, $lidos)
        if ($fimCabecalho -lt 0) {
            $textoAscii = [System.Text.Encoding]::ASCII.GetString($memoria.ToArray())
            $fimCabecalho = $textoAscii.IndexOf("`r`n`r`n")
            if ($fimCabecalho -ge 0) {
                $inicioCorpo = $fimCabecalho + 4
                $cabecalhos = $textoAscii.Substring(0, $fimCabecalho)
                if ($cabecalhos -match '(?im)^Content-Length:\s*(\d+)') {
                    $tamanhoCorpo = [int]$Matches[1]
                }
            }
        }
        if ($inicioCorpo -ge 0 -and $memoria.Length -ge $inicioCorpo + $tamanhoCorpo) { break }
    }
    $todos = $memoria.ToArray()
    if ($inicioCorpo -lt 0 -or $inicioCorpo -gt $todos.Length) { return $null }
    return $codificacao.GetString($todos, $inicioCorpo, $todos.Length - $inicioCorpo)
}

function Enviar-Resposta($fluxo, [int]$status, [string]$motivo, [string]$tipo, [string[]]$partes) {
    $cabecalhos = "HTTP/1.1 $status $motivo`r`nContent-Type: $tipo`r`n" +
        "Transfer-Encoding: chunked`r`nConnection: close`r`n`r`n"
    $bytesCabecalhos = [System.Text.Encoding]::ASCII.GetBytes($cabecalhos)
    $fluxo.Write($bytesCabecalhos, 0, $bytesCabecalhos.Length)
    foreach ($parte in $partes) {
        $bytes = $codificacao.GetBytes($parte)
        $cabecalhoParte = [System.Text.Encoding]::ASCII.GetBytes(('{0:x}' -f $bytes.Length) + "`r`n")
        $fimParte = [System.Text.Encoding]::ASCII.GetBytes("`r`n")
        $fluxo.Write($cabecalhoParte, 0, $cabecalhoParte.Length)
        $fluxo.Write($bytes, 0, $bytes.Length)
        $fluxo.Write($fimParte, 0, $fimParte.Length)
        $fluxo.Flush()
        if ($AtrasoEmMilissegundos -gt 0) { Start-Sleep -Milliseconds $AtrasoEmMilissegundos }
    }
    $terminador = [System.Text.Encoding]::ASCII.GetBytes("0`r`n`r`n")
    $fluxo.Write($terminador, 0, $terminador.Length)
    $fluxo.Flush()
}

function Gerar-EventoSse([string]$texto) {
    $evento = @{ choices = @(@{ delta = @{ content = $texto } }) } |
        ConvertTo-Json -Depth 6 -Compress
    return "data: $evento`n`n"
}

try {
    while ($true) {
        if (-not $ouvinte.Pending()) {
            Start-Sleep -Milliseconds 10
            continue
        }
        $cliente = $ouvinte.AcceptTcpClient()
        try {
            $fluxo = $cliente.GetStream()
            $fluxo.ReadTimeout = 5000
            $corpo = Ler-CorpoDaRequisicao $fluxo
            if ($null -eq $corpo) { continue }
            try {
                $json = $corpo | ConvertFrom-Json
            } catch {
                $erro = '{"error":{"message":"JSON inválido no servidor simulado"}}'
                Enviar-Resposta $fluxo 400 'Bad Request' 'application/json' @($erro)
                continue
            }
            $mensagens = @($json.messages)
            $ultima = @($mensagens | Where-Object { $_.role -eq 'user' } | Select-Object -Last 1)
            $pergunta = if ($ultima.Count -gt 0) { [string]$ultima[0].content } else { '' }
            if ($pergunta -match '^ERRO') {
                $erro = '{"error":{"message":"erro simulado solicitado pelo usuário"}}'
                Enviar-Resposta $fluxo 400 'Bad Request' 'application/json' @($erro)
                continue
            }
            if ($pergunta -match '^SEM_STREAM') {
                $conteudo = "Resposta JSON simulada para: $pergunta"
                $resposta = @{ choices = @(@{ message = @{ role = 'assistant'; content = $conteudo } }) } |
                    ConvertTo-Json -Depth 6 -Compress
                Enviar-Resposta $fluxo 200 'OK' 'application/json' @($resposta)
                continue
            }
            $sistema = @($mensagens | Where-Object { $_.role -eq 'system' } | Select-Object -First 1)
            $temContexto = ($sistema.Count -gt 0) -and
                ([string]$sistema[0].content -match 'Trechos recuperados')
            $fontes = @()
            if ($temContexto) {
                $fontes = @([regex]::Matches([string]$sistema[0].content, 'Fonte: (.+)') |
                    ForEach-Object { $_.Groups[1].Value.Trim() })
            }
            $resposta = "Simulação local: recebi $($mensagens.Count) mensagem(ns)."
            if ($temContexto) {
                $resposta += " Contexto com $($fontes.Count) trecho(s): $($fontes -join ', ')."
            } else {
                $resposta += " Nenhum contexto recuperado."
            }
            $resposta += " Pergunta: $pergunta"
            $partes = @()
            for ($i = 0; $i -lt $resposta.Length; $i += 24) {
                $partes += Gerar-EventoSse $resposta.Substring($i, [Math]::Min(24, $resposta.Length - $i))
            }
            $partes += "data: [DONE]`n`n"
            Enviar-Resposta $fluxo 200 'OK' 'text/event-stream' $partes
        } finally {
            $cliente.Close()
        }
    }
} finally {
    $ouvinte.Stop()
}
