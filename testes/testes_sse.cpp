#include "analisador_sse.hpp"
#include "resposta_llm.hpp"
#include "testes.hpp"
#include <algorithm>
#include <string>
#include <vector>

TESTE(sse_processa_eventos_fatiados) {
    std::vector<std::string> eventos;
    AnalisadorSse analisador([&](std::string_view evento) { eventos.emplace_back(evento); });
    const std::string fluxo =
        "data: {\"choices\":[{\"delta\":{\"content\":\"Ol\"}}]}\r\n\r\n"
        ": comentário\n\n"
        "data: {\"choices\":[{\"delta\":{\"content\":\"á\"}}]}\n\n"
        "data: [DONE]\n\n";
    for (size_t i = 0; i < fluxo.size(); i += 7) {
        analisador.consumir(fluxo.data() + i, std::min<size_t>(7, fluxo.size() - i));
    }
    analisador.finalizar();
    VERIFICAR(eventos.size() == 3);
    VERIFICAR_TEXTO(eventos[0], "{\"choices\":[{\"delta\":{\"content\":\"Ol\"}}]}");
    VERIFICAR_TEXTO(eventos[1], "{\"choices\":[{\"delta\":{\"content\":\"á\"}}]}");
    VERIFICAR_TEXTO(eventos[2], "[DONE]");
}

TESTE(sse_extrai_conteudo_e_erro) {
    VERIFICAR_TEXTO(
        extrair_conteudo_evento("{\"choices\":[{\"delta\":{\"content\":\"Olá\"}}]}"), "Olá");
    VERIFICAR(extrair_conteudo_evento("[DONE]").empty());
    VERIFICAR(extrair_conteudo_evento(
                  "{\"choices\":[{\"delta\":{\"role\":\"assistant\"}}]}")
                  .empty());
    const std::string corpo =
        "{\"choices\":[{\"message\":{\"role\":\"assistant\",\"content\":\"Resposta final\"}}]}";
    VERIFICAR_TEXTO(extrair_conteudo_resposta(corpo), "Resposta final");
    bool lancou = false;
    try {
        extrair_conteudo_evento("{\"error\":{\"message\":\"limite excedido\"}}");
    } catch (const ErroRespostaLlm& erro) {
        lancou = std::string(erro.what()) == "limite excedido";
    }
    VERIFICAR(lancou);
    VERIFICAR_TEXTO(extrair_mensagem_erro("{\"error\":{\"message\":\"chave inválida\"}}"),
                    "chave inválida");
    VERIFICAR_TEXTO(extrair_mensagem_erro("texto puro"), "texto puro");
}
