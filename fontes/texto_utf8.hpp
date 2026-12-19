#pragma once

#include <string>

std::wstring texto_utf8_para_utf16(const std::string& texto);
std::string texto_utf16_para_utf8(const std::wstring& texto);
void remover_bom_utf8(std::string& texto);
