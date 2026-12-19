# Arquitetura e desempenho

O PrototipoIA foi projetado para ter o menor tempo de inicialização e o menor consumo
de recursos possível em um protótipo de integração com LLMs no Windows.

## Decisões de desempenho

- C++20 nativo, compilado com MSVC usando `/O2` (otimização de velocidade), `/GL` e
  `/LTCG` (otimização global e em tempo de link) e `/MT` (biblioteca de execução C++
  estática, sem DLLs extras).
- WinHTTP diretamente, sem bibliotecas de terceiros: reaproveita a pilha TLS do
  Windows (Schannel), suporta proxy do sistema e descompactação gzip/deflate.
- Respostas em streaming via Server-Sent Events: cada token é repassado ao console
  assim que chega, sem esperar a resposta completa.
- Parser JSON próprio, com decodificação de escapes Unicode e pares substitutos.
- Índice BM25 em memória com tokenização única e vetores de frequência ordenados,
  evitando dependências e acesso a disco durante a busca.

## Fluxo de uma pergunta

1. O aplicativo carrega a configuração (arquivo e variáveis de ambiente).
2. Se houver diretório de documentos, lê os arquivos de texto e cria o índice BM25.
3. Para cada pergunta, busca os trechos mais bem pontuados e monta o prompt de sistema.
4. O cliente WinHTTP envia um POST para `/chat/completions` com `stream: true`.
5. Os eventos SSE são interpretados e o texto é exibido incrementalmente.
6. A pergunta e a resposta são adicionadas ao histórico da sessão.

## Estrutura do código

- `fontes/principal.cpp`: ponto de entrada e seleção do modo de execução.
- `fontes/aplicacao.cpp` e `fontes/laco_interativo.cpp`: orquestração da conversa.
- `fontes/cliente_llm.cpp`: montagem da requisição e tratamento do streaming.
- `fontes/http_winhttp.cpp`: transporte HTTP/HTTPS com WinHTTP.
- `fontes/analisador_sse.cpp`: parser incremental de Server-Sent Events.
- `fontes/indice_documentos.cpp` e `fontes/busca.cpp`: indexação e busca BM25.
- `testes/`: testes automatizados, incluindo um servidor HTTP simulado local.
