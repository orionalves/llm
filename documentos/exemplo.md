# PrototipoIA — guia rápido

O PrototipoIA é um executável nativo do Windows escrito em C++20, sem dependências
externas, que conversa com qualquer API compatível com OpenAI Chat Completions.

## Compilação

Requisitos: Visual Studio 2022 (com a carga de trabalho de desenvolvimento em C++)
e CMake 3.20 ou superior.

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

O executável é gerado em `build/Release/prototipo_ia.exe`.

## Configuração

As opções podem ser definidas no arquivo `configuracao.ini` (copie
`configuracao.exemplo.ini`) ou em variáveis de ambiente. As variáveis de ambiente
têm prioridade sobre o arquivo.

- `IA_CHAVE_API`: chave da API. Para a OpenAI, `OPENAI_API_KEY` também é aceita.
- `IA_URL_BASE`: URL base compatível com OpenAI. O padrão é `https://api.openai.com/v1`.
- `IA_MODELO`: nome do modelo. O padrão é `gpt-4o-mini`.
- `IA_DIRETORIO_DOCUMENTOS`: pasta com arquivos `.txt`, `.md` e `.markdown` usados na recuperação.
- `IA_TRECHOS_RECUPERADOS`: quantidade de trechos injetados no prompt (padrão 4).
- `IA_DEPURAR`: quando verdadeiro, mostra a requisição e o status HTTP no stderr.

Para usar um servidor local sem chave, como o Ollama:

```powershell
$env:IA_URL_BASE = "http://localhost:11434/v1"
$env:IA_MODELO = "llama3.2"
.\build\Release\prototipo_ia.exe "Explique o que é um índice invertido"
```

## Recuperação de documentos

Quando `IA_DIRETORIO_DOCUMENTOS` aponta para uma pasta com documentos de texto, o
PrototipoIA cria um índice BM25 em memória na inicialização. A cada pergunta, os
trechos mais relevantes são inseridos no prompt de sistema com a origem de cada um,
e o modelo é instruído a citar as fontes no formato `[número]`. Digite `/recarregar`
no modo interativo para reindexar os arquivos sem fechar o programa.

## Modo interativo

Execute o programa sem argumentos para conversar em um laço interativo. Os comandos
disponíveis são `/ajuda`, `/limpar`, `/recarregar` e `/sair`. O histórico da conversa
é mantido em memória durante a sessão.
