#include "cliente_llm.hpp"
#include "resposta_llm.hpp"
#include "servidor_teste.hpp"
#include "testes.hpp"
#include <string>
#include <vector>

namespace {

Configuracao configuracao_de_teste(unsigned short porta) {
    Configuracao configuracao;
    configuracao.url_base = "http://127.0.0.1:" + std::to_string(porta) + "/v1";
    configuracao.chave_api = "chave-teste";
    configuracao.modelo = "modelo-teste";
    configuracao.tempo_limite_segundos = 10;
    return configuracao;
}

}  // namespace

TESTE(cliente_llm_transmite_sse_em_partes) {
    RespostaSimulada resposta;
    resposta.tipo_conteudo = "text/event-stream";
    resposta.partes = {
        "data: {\"choices\":[{\"delta\":{\"content\":\"Ol\"}}]}\n\n",
        "data: {\"choices\":[{\"delta\":{\"content\":\"á\"}}]}\n\ndata: [DONE]\n\n"};
    resposta.atraso_entre_partes_milissegundos = 5;
    ServidorTeste servidor(resposta);
    ClienteLlm cliente(configuracao_de_teste(servidor.porta()));
    std::vector<std::string> pedacos;
    const std::string texto = cliente.conversar({{"user", "Oi \"tudo\" bem?\n"}},
        [&](const std::string& pedaco) { pedacos.push_back(pedaco); });
    VERIFICAR_TEXTO(texto, "Olá");
    VERIFICAR(pedacos.size() == 2);
    VERIFICAR_TEXTO(pedacos[0], "Ol");
    VERIFICAR_TEXTO(pedacos[1], "á");
    const std::string requisicao = servidor.ultima_requisicao();
    VERIFICAR(requisicao.find("POST /v1/chat/completions HTTP/1.1") != std::string::npos);
    VERIFICAR(requisicao.find("Authorization: Bearer chave-teste") != std::string::npos);
    VERIFICAR(requisicao.find("\"model\":\"modelo-teste\"") != std::string::npos);
    VERIFICAR(requisicao.find("\"stream\":true") != std::string::npos);
    VERIFICAR(requisicao.find("\"content\":\"Oi \\\"tudo\\\" bem?\\n\"") != std::string::npos);
}

TESTE(cliente_llm_aceita_resposta_json_sem_streaming) {
    RespostaSimulada resposta;
    resposta.tipo_conteudo = "application/json";
    resposta.partes = {
        "{\"choices\":[{\"message\":{\"role\":\"assistant\",",
        "\"content\":\"Resposta única\"}}]}"};
    ServidorTeste servidor(resposta);
    ClienteLlm cliente(configuracao_de_teste(servidor.porta()));
    std::vector<std::string> pedacos;
    const std::string texto = cliente.conversar({{"user", "Oi"}},
        [&](const std::string& pedaco) { pedacos.push_back(pedaco); });
    VERIFICAR_TEXTO(texto, "Resposta única");
    VERIFICAR(pedacos.size() == 1);
    VERIFICAR_TEXTO(pedacos[0], "Resposta única");
    servidor.ultima_requisicao();
}

TESTE(cliente_llm_relata_erro_http) {
    RespostaSimulada resposta;
    resposta.status = 401;
    resposta.tipo_conteudo = "application/json";
    resposta.partes = {"{\"error\":{\"message\":\"Chave inválida\"}}"};
    ServidorTeste servidor(resposta);
    ClienteLlm cliente(configuracao_de_teste(servidor.porta()));
    std::string mensagem;
    try {
        cliente.conversar({{"user", "Oi"}}, [](const std::string&) {});
    } catch (const ErroRespostaLlm& erro) {
        mensagem = erro.what();
    }
    VERIFICAR(mensagem.find("HTTP 401") != std::string::npos);
    VERIFICAR(mensagem.find("Chave inválida") != std::string::npos);
    servidor.ultima_requisicao();
}

TESTE(cliente_llm_relata_erro_em_evento_sse) {
    RespostaSimulada resposta;
    resposta.tipo_conteudo = "text/event-stream";
    resposta.partes = {"data: {\"error\":{\"message\":\"Falha no modelo\"}}\n\n"};
    ServidorTeste servidor(resposta);
    ClienteLlm cliente(configuracao_de_teste(servidor.porta()));
    std::string mensagem;
    try {
        cliente.conversar({{"user", "Oi"}}, [](const std::string&) {});
    } catch (const std::exception& erro) {
        mensagem = erro.what();
    }
    VERIFICAR_TEXTO(mensagem, "Falha no modelo");
    servidor.ultima_requisicao();
}
