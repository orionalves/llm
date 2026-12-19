#pragma once

#include <string>
#include <windows.h>
#include <winhttp.h>

struct EnderecoHttp {
    bool seguro = true;
    std::wstring host;
    INTERNET_PORT porta = 0;
    std::wstring caminho;
};

EnderecoHttp analisar_endereco_http(const std::string& endereco);
