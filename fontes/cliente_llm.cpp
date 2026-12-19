#include "cliente_llm.hpp"
#include "analisador_sse.hpp"
#include "corpo_requisicao.hpp"
#include "http_winhttp.hpp"
#include "resposta_llm.hpp"
#include <iostream>
#include <utility>

namespace {

bool e_espaco_simples(char caractere) {
    return caractere == ' ' || caractere == '\n' || caractere == '\r' || caractere == '\t';
}

bool contem_apenas_espacos(const char* dados, size_t tamanho) {
    for (size_t i = 0; i < tamanho; ++i) {
        if (!e_espaco_simples(dados[i])) return false;
    }
    return true;
}

void adicionar_cabecalhos(const Configuracao& configuracao, RequisicaoHttp& requisicao) {
    requisicao.cabecalhos = "Content-Type: application/json\r\nAccept: text/event-stream\r\n";
    if (!configuracao.chave_api.empty()) {
        requisicao.cabecalhos += "Authorization: Bearer " + configuracao.chave_api + "\r\n";
    }
}

}  // namespace

ClienteLlm::ClienteLlm(Configuracao configuracao)
    : configuracao_(std::move(configuracao)) {}

std::string ClienteLlm::conversar(const std::vector<Mensagem>& mensagens,
                                  const AoReceberTexto& ao_receber_texto) const {
    RequisicaoHttp requisicao;
    requisicao.endereco = configuracao_.endpoint_chat();
    requisicao.corpo = montar_corpo_requisicao(configuracao_, mensagens);
    requisicao.tempo_limite_segundos = configuracao_.tempo_limite_segundos;
    adicionar_cabecalhos(configuracao_, requisicao);
    if (configuracao_.depurar) {
        std::cerr << "[depurar] POST " << requisicao.endereco << "\n";
        std::cerr << "[depurar] corpo: " << requisicao.corpo << "\n";
    }
    std::string corpo_json;
    std::string corpo_erro;
    bool modo_sse = false;
    bool modo_definido = false;
    std::string texto_acumulado;
    AnalisadorSse analisador([&](std::string_view evento) {
        const std::string conteudo = extrair_conteudo_evento(evento);
        if (conteudo.empty()) return;
        texto_acumulado += conteudo;
        ao_receber_texto(conteudo);
    });
    const RespostaHttp resposta = enviar_requisicao_http_streaming(
        requisicao,
        [&](const RespostaHttp& cabecalhos, const char* dados, size_t tamanho) {
            if (cabecalhos.status >= 400) {
                corpo_erro.append(dados, tamanho);
                return;
            }
            if (!modo_definido && !contem_apenas_espacos(dados, tamanho)) {
                for (size_t i = 0; i < tamanho; ++i) {
                    if (e_espaco_simples(dados[i])) continue;
                    modo_sse = dados[i] != '{';
                    break;
                }
                modo_definido = true;
            }
            if (modo_sse) {
                analisador.consumir(dados, tamanho);
            } else {
                corpo_json.append(dados, tamanho);
            }
        });
    if (configuracao_.depurar) {
        std::cerr << "[depurar] status HTTP " << resposta.status << "\n";
    }
    if (resposta.status >= 400) {
        throw ErroRespostaLlm("HTTP " + std::to_string(resposta.status) + ": " +
                              extrair_mensagem_erro(corpo_erro));
    }
    if (modo_sse) {
        analisador.finalizar();
    } else if (!corpo_json.empty()) {
        texto_acumulado = extrair_conteudo_resposta(corpo_json);
        if (!texto_acumulado.empty()) ao_receber_texto(texto_acumulado);
    }
    if (texto_acumulado.empty()) throw ErroRespostaLlm("a API não retornou conteúdo");
    return texto_acumulado;
}
