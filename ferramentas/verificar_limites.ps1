param(
    [string]$Raiz = (Split-Path -Parent $PSScriptRoot)
)

$ErrorActionPreference = 'Stop'
$extensoes = @('.cpp', '.hpp', '.h', '.c')
$ignorar = @('build', '.git', 'out')
$falhas = @()

$arquivos = Get-ChildItem -Path $Raiz -Recurse -File | Where-Object {
    $extensoes -contains $_.Extension.ToLowerInvariant() -and
    -not ($_.FullName.Substring($Raiz.Length).Split([IO.Path]::DirectorySeparatorChar) |
        Where-Object { $ignorar -contains $_ })
}

foreach ($arquivo in $arquivos) {
    $linhas = Get-Content -LiteralPath $arquivo.FullName -Encoding UTF8
    $codigo = 0
    for ($i = 0; $i -lt $linhas.Count; $i++) {
        $numero = $i + 1
        $linha = $linhas[$i]
        if ($linha.Length -gt 100) {
            $falhas += "$($arquivo.FullName):$numero tem $($linha.Length) caracteres (máx. 100)"
        }
        $limpa = $linha.Trim()
        if ($limpa -eq '') { continue }
        if ($limpa.StartsWith('//') -or $limpa.StartsWith('/*') -or
            $limpa.StartsWith('*') -or $limpa.StartsWith('*/')) { continue }
        if ($limpa.StartsWith('#include') -or $limpa -eq '#pragma once') { continue }
        $codigo++
    }
    if ($codigo -gt 100) {
        $falhas += "$($arquivo.FullName) tem $codigo linhas de código (máx. 100)"
    }
}

if ($falhas.Count -gt 0) {
    $falhas | ForEach-Object { Write-Host $_ }
    exit 1
}
Write-Host "Limites verificados em $($arquivos.Count) arquivos: tudo dentro do permitido."
