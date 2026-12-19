# PrototipoIA

Protótipo de aplicação nativa para Windows, em **C++20**, que conversa com APIs de LLM
compatíveis com OpenAI Chat Completions. Inclui streaming de respostas, histórico de
conversa e recuperação de documentos local (RAG) com índice BM25 em memória.

Versão atual: **0.2.0**.

## Por que é performático

- Binário nativo sem dependências externas: apenas a biblioteca padrão do C++ e o
  WinHTTP do Windows (TLS via Schannel, proxy do sistema e descompactação gzip/deflate).
- Compilação com MSVC usando `/O2`, `/GL`, `/LTCG` e runtime estático `/MT`.
- Respostas em streaming por Server-Sent Events: o texto aparece no console conforme
  chega, sem esperar a resposta inteira.
- Parser JSON e parser SSE próprios, incrementais e sem alocações desnecessárias.
- Índice BM25 em memória, com tokenização que trata acentos e palavras vazias do
  português; a busca não acessa o disco.
- Sem banco de dados nesta versão: o índice é reconstruído em memória a cada
  inicialização (e com `/recarregar` no modo interativo).

## Requisitos

- Windows 10 ou superior (x64).
- Visual Studio 2022 com a carga de trabalho **Desenvolvimento para desktop com C++**.
- CMake 3.20 ou superior.

## Compilação

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

O executável fica em `build\Release\prototipo_ia.exe` e os testes em
`build\Release\testes.exe`.

## Configuração

Copie `configuracao.exemplo.ini` para `configuracao.ini` e edite os valores, ou use
variáveis de ambiente (que têm prioridade sobre o arquivo):

| Variável | Padrão | Descrição |
| --- | --- | --- |
| `IA_URL_BASE` | `https://api.openai.com/v1` | URL base compatível com OpenAI. O sufixo `/chat/completions` é adicionado se faltar. |
| `IA_CHAVE_API` | vazio | Chave da API enviada como `Authorization: Bearer`. Para OpenAI, `OPENAI_API_KEY` também funciona. |
| `IA_MODELO` | `gpt-4o-mini` | Nome do modelo. |
| `IA_TEMPERATURA` | `0.2` | Temperatura de geração. |
| `IA_MAXIMO_TOKENS` | `1024` | Limite de tokens da resposta (`0` omite o campo). |
| `IA_DIRETORIO_DOCUMENTOS` | vazio | Pasta com arquivos `.txt`, `.md` e `.markdown` para recuperação. |
| `IA_TRECHOS_RECUPERADOS` | `4` | Quantidade de trechos injetados no prompt. |
| `IA_TAMANHO_MAXIMO_TRECHO` | `1200` | Tamanho máximo de cada trecho, em bytes. |
| `IA_TEMPO_LIMITE_SEGUNDOS` | `120` | Tempo limite das operações HTTP. |
| `IA_INSTRUCAO_SISTEMA` | assistente em pt-BR | Prompt de sistema base. |
| `IA_DEPURAR` | `false` | Mostra a requisição e o status HTTP no stderr. |
| `IA_ARQUIVO_CONFIGURACAO` | `configuracao.ini` | Caminho alternativo do arquivo INI. |

Para OpenAI (via `configuracao.ini` ou ambiente):

```powershell
$env:OPENAI_API_KEY = "sk-..."
.\build\Release\prototipo_ia.exe "Explique em uma frase o que é BM25."
```

Para um servidor local compatível com OpenAI, como o Ollama (sem chave):

```powershell
$env:IA_URL_BASE = "http://localhost:11434/v1"
$env:IA_MODELO = "llama3.2"
.\build\Release\prototipo_ia.exe "Olá!"
```

Também funciona com Groq, OpenRouter, LM Studio, vLLM e outros provedores que exponham
`POST /chat/completions` com `stream: true`.

## Uso

```text
prototipo_ia [opções] [--] [pergunta...]
```

- **Pergunta única**: `prototipo_ia "Qual a capital da França?"`
- **Entrada padrão**: `"Explique X" | prototipo_ia` (lê a entrada e encerra).
- **Modo interativo**: execute sem argumentos (ou com `--interativo`). Comandos:
  `/ajuda`, `/limpar`, `/recarregar` e `/sair`.
- **Opções**: `--ajuda`, `--versao`, `--depurar`, `--interativo`,
  `--configuracao <arquivo>` e `--` para tratar o restante como pergunta.

No modo de pergunta única, o texto da resposta vai para `stdout` e avisos vão para
`stderr`, facilitando o uso em scripts. Enquanto a IA ainda não começou a responder, o
console exibe a animação `⠋ Pensando...`; ela só aparece quando `stderr` é um terminal
e é apagada assim que o primeiro trecho da resposta chega (ou em caso de erro).

## Recuperação de documentos

Aponte `IA_DIRETORIO_DOCUMENTOS` (ou `diretorio_documentos`) para uma pasta com
arquivos de texto. Exemplo com a pasta `documentos/` deste repositório:

```powershell
$env:IA_DIRETORIO_DOCUMENTOS = "documentos"
.\build\Release\prototipo_ia.exe "Como configurar a chave da API?"
```

A cada pergunta, os trechos mais bem pontuados pelo BM25 são inseridos no prompt de
sistema com a origem e o modelo é instruído a citá-los como `[1]`, `[2]` etc. O
índice é opcional: sem `IA_DIRETORIO_DOCUMENTOS`, o aplicativo funciona apenas como
cliente de chat.

## Testes e lint

```powershell
ctest --test-dir build -C Release --output-on-failure
pwsh -File ferramentas/verificar_limites.ps1
```

Os testes cobrem JSON (incluindo escapes Unicode), SSE fatiado, configuração, busca
e segmentação, além de um servidor HTTP local simulado que valida o cliente WinHTTP
em streaming, resposta JSON sem streaming e erros HTTP/SSE.

Para testar o executável sem chave de API, suba o servidor simulado em outro terminal:

```powershell
powershell -File ferramentas/servidor_simulado.ps1 -Porta 18080
$env:IA_URL_BASE = "http://127.0.0.1:18080/v1"
$env:IA_CHAVE_API = "teste"
.\build\Release\prototipo_ia.exe "Olá, servidor simulado!"
```

O servidor simulado responde em SSE, informa se recebeu contexto recuperado e
simula erros quando a pergunta começa com `ERRO`.

## Estrutura

```text
fontes/       código-fonte C++ (um módulo por responsabilidade, arquivos curtos)
testes/       testes automatizados e servidor HTTP simulado
documentos/   documentos de exemplo para a recuperação
ferramentas/  lint de limites e servidor simulado em PowerShell
```

Principais módulos: `principal.cpp` (entrada), `aplicacao.cpp` e `laco_interativo.cpp`
(conversa), `indicador_pensando.cpp` (animação de espera), `cliente_llm.cpp` (requisição
e streaming), `http_winhttp.cpp` (transporte),
`analisador_sse.cpp`, `json_*` (JSON), `indice_documentos.cpp` e `busca.cpp` (BM25).

## Limitações do protótipo

- Suporta apenas a API de Chat Completions no formato OpenAI.
- O histórico não é persistido em disco e cresce durante a sessão (use `/limpar`).
- A busca é lexical (BM25), sem embeddings, stemming ou reranking.
- O índice é recalculado a cada inicialização; volumes grandes de documentos pedem
  persistência (por exemplo, SQLite ou índice invertido em disco) em uma próxima versão.
- Não há contagem exata de tokens nem truncamento automático do histórico.
