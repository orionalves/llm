#include "http_winhttp.hpp"
#include "alca_winhttp.hpp"
#include "endereco_http.hpp"
#include "http_winhttp_util.hpp"
#include "texto_utf8.hpp"
#include "versao.hpp"
#include <string>

namespace {

void enviar_corpo(HINTERNET pedido, const std::string& corpo) {
    size_t total_escrito = 0;
    while (total_escrito < corpo.size()) {
        DWORD escrito = 0;
        const DWORD restante = static_cast<DWORD>(corpo.size() - total_escrito);
        const char* const inicio = corpo.data() + total_escrito;
        if (!WinHttpWriteData(pedido, inicio, restante, &escrito)) {
            falhar_http("falha ao enviar o corpo HTTP");
        }
        if (escrito == 0) falhar_http("envio HTTP interrompido");
        total_escrito += escrito;
    }
}

void receber_corpo(HINTERNET pedido, const RespostaHttp& resposta,
                   const AoReceberBlocoHttp& ao_receber_bloco) {
    for (;;) {
        DWORD disponivel = 0;
        if (!WinHttpQueryDataAvailable(pedido, &disponivel)) {
            falhar_http("falha ao consultar dados disponíveis");
        }
        if (disponivel == 0) break;
        std::string bloco(disponivel, '\0');
        DWORD lidos = 0;
        if (!WinHttpReadData(pedido, bloco.data(), disponivel, &lidos)) {
            falhar_http("falha ao ler a resposta HTTP");
        }
        if (lidos == 0) break;
        bloco.resize(lidos);
        if (ao_receber_bloco) ao_receber_bloco(resposta, bloco.data(), bloco.size());
    }
}

}  // namespace

RespostaHttp enviar_requisicao_http_streaming(const RequisicaoHttp& requisicao,
                                              const AoReceberBlocoHttp& ao_receber_bloco) {
    const EnderecoHttp endereco = analisar_endereco_http(requisicao.endereco);
    const std::wstring agente =
        texto_utf8_para_utf16(std::string("PrototipoIA/") + VERSAO_APLICACAO);
    AlcaWinHttp sessao(WinHttpOpen(agente.c_str(), WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                   WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0));
    if (!sessao) falhar_http("falha ao abrir a sessão WinHTTP");
    const int tempo = static_cast<int>(requisicao.tempo_limite_segundos * 1000);
    if (!WinHttpSetTimeouts(sessao.get(), tempo, tempo, tempo, tempo)) {
        falhar_http("falha ao configurar os tempos limite HTTP");
    }
    AlcaWinHttp conexao(
        WinHttpConnect(sessao.get(), endereco.host.c_str(), endereco.porta, 0));
    if (!conexao) falhar_http("falha ao conectar ao servidor");
    const std::wstring metodo = texto_utf8_para_utf16(requisicao.metodo);
    const DWORD opcoes = endereco.seguro ? WINHTTP_FLAG_SECURE : 0;
    AlcaWinHttp pedido(WinHttpOpenRequest(conexao.get(), metodo.c_str(),
                                          endereco.caminho.c_str(), nullptr,
                                          WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                          opcoes));
    if (!pedido) falhar_http("falha ao abrir a requisição HTTP");
    configurar_descompactacao_http(pedido.get());
    std::wstring cabecalhos = texto_utf8_para_utf16(requisicao.cabecalhos);
    LPCWSTR ponteiro_cabecalhos = WINHTTP_NO_ADDITIONAL_HEADERS;
    DWORD tamanho_cabecalhos = 0;
    if (!cabecalhos.empty()) {
        ponteiro_cabecalhos = cabecalhos.c_str();
        tamanho_cabecalhos = static_cast<DWORD>(-1);
    }
    const DWORD tamanho_corpo = static_cast<DWORD>(requisicao.corpo.size());
    if (!WinHttpSendRequest(pedido.get(), ponteiro_cabecalhos, tamanho_cabecalhos,
                            WINHTTP_NO_REQUEST_DATA, 0, tamanho_corpo, 0)) {
        falhar_http("falha ao enviar os cabeçalhos HTTP");
    }
    if (!requisicao.corpo.empty()) enviar_corpo(pedido.get(), requisicao.corpo);
    if (!WinHttpReceiveResponse(pedido.get(), nullptr)) {
        falhar_http("falha ao receber a resposta HTTP");
    }
    const RespostaHttp resposta = ler_cabecalhos_http(pedido.get());
    receber_corpo(pedido.get(), resposta, ao_receber_bloco);
    return resposta;
}
