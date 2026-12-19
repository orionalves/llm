#pragma once

#include "texto_utf8.hpp"
#include <filesystem>
#include <string>

// O aplicativo usa UTF-8; o sistema de arquivos do Windows usa UTF-16.
inline std::filesystem::path caminho_de_texto_utf8(const std::string& texto) {
    return std::filesystem::path(texto_utf8_para_utf16(texto));
}

inline std::string texto_de_caminho_utf8(const std::filesystem::path& caminho) {
    const std::u8string texto = caminho.u8string();
    return std::string(reinterpret_cast<const char*>(texto.data()), texto.size());
}
