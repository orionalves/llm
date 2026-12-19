#pragma once

#include "http_winhttp.hpp"
#include <string>
#include <windows.h>
#include <winhttp.h>

[[noreturn]] void falhar_http(const std::string& mensagem, DWORD codigo = GetLastError());
void configurar_descompactacao_http(HINTERNET requisicao);
RespostaHttp ler_cabecalhos_http(HINTERNET requisicao);
