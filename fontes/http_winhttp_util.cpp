#include "http_winhttp_util.hpp"
#include "texto_utf8.hpp"

[[noreturn]] void falhar_http(const std::string& mensagem, DWORD codigo) {
    throw ErroHttp(mensagem + " (código WinHTTP " + std::to_string(codigo) + ")");
}

void configurar_descompactacao_http(HINTERNET requisicao) {
    DWORD descompactacao =
        WINHTTP_DECOMPRESSION_FLAG_GZIP | WINHTTP_DECOMPRESSION_FLAG_DEFLATE;
    WinHttpSetOption(requisicao, WINHTTP_OPTION_DECOMPRESSION, &descompactacao,
                     sizeof(descompactacao));
}

RespostaHttp ler_cabecalhos_http(HINTERNET requisicao) {
    RespostaHttp resposta;
    DWORD tamanho_status = sizeof(resposta.status);
    if (!WinHttpQueryHeaders(requisicao,
                             WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                             WINHTTP_HEADER_NAME_BY_INDEX, &resposta.status,
                             &tamanho_status, WINHTTP_NO_HEADER_INDEX)) {
        falhar_http("falha ao consultar o status HTTP");
    }
    wchar_t tipo[256] = {};
    DWORD tamanho_tipo = sizeof(tipo);
    if (WinHttpQueryHeaders(requisicao, WINHTTP_QUERY_CONTENT_TYPE,
                            WINHTTP_HEADER_NAME_BY_INDEX, tipo, &tamanho_tipo,
                            WINHTTP_NO_HEADER_INDEX)) {
        resposta.tipo_conteudo =
            texto_utf16_para_utf8(std::wstring(tipo, tamanho_tipo / sizeof(wchar_t)));
    }
    return resposta;
}
