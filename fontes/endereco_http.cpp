#include "endereco_http.hpp"
#include "http_winhttp.hpp"
#include "texto_utf8.hpp"
#include <vector>

EnderecoHttp analisar_endereco_http(const std::string& endereco) {
    const std::wstring endereco_amplo = texto_utf8_para_utf16(endereco);
    std::vector<wchar_t> buffer(endereco_amplo.begin(), endereco_amplo.end());
    buffer.push_back(L'\0');
    URL_COMPONENTS partes{};
    partes.dwStructSize = sizeof(partes);
    partes.dwHostNameLength = static_cast<DWORD>(-1);
    partes.dwUrlPathLength = static_cast<DWORD>(-1);
    partes.dwExtraInfoLength = static_cast<DWORD>(-1);
    if (!WinHttpCrackUrl(buffer.data(), 0, 0, &partes)) {
        throw ErroHttp("endereço HTTP inválido: " + endereco);
    }
    if (partes.nScheme != INTERNET_SCHEME_HTTP && partes.nScheme != INTERNET_SCHEME_HTTPS) {
        throw ErroHttp("esquema HTTP não suportado: " + endereco);
    }
    EnderecoHttp resultado;
    resultado.seguro = partes.nScheme == INTERNET_SCHEME_HTTPS;
    resultado.host.assign(partes.lpszHostName, partes.dwHostNameLength);
    resultado.porta = partes.nPort;
    resultado.caminho.assign(partes.lpszUrlPath, partes.dwUrlPathLength);
    if (partes.lpszExtraInfo && partes.dwExtraInfoLength > 0) {
        resultado.caminho.append(partes.lpszExtraInfo, partes.dwExtraInfoLength);
    }
    if (resultado.caminho.empty()) resultado.caminho = L"/";
    return resultado;
}
