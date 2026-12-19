#include "texto_utf8.hpp"
#include <stdexcept>
#include <windows.h>

std::wstring texto_utf8_para_utf16(const std::string& texto) {
    if (texto.empty()) return {};
    const int tamanho = MultiByteToWideChar(
        CP_UTF8, 0, texto.data(), static_cast<int>(texto.size()), nullptr, 0);
    if (tamanho <= 0) throw std::runtime_error("falha ao converter texto UTF-8 para UTF-16");
    std::wstring resultado(static_cast<size_t>(tamanho), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, texto.data(), static_cast<int>(texto.size()),
                        resultado.data(), tamanho);
    return resultado;
}

void remover_bom_utf8(std::string& texto) {
    if (texto.size() >= 3 && static_cast<unsigned char>(texto[0]) == 0xEF &&
        static_cast<unsigned char>(texto[1]) == 0xBB &&
        static_cast<unsigned char>(texto[2]) == 0xBF) {
        texto.erase(0, 3);
    }
}

std::string texto_utf16_para_utf8(const std::wstring& texto) {
    if (texto.empty()) return {};
    const int tamanho = WideCharToMultiByte(CP_UTF8, 0, texto.data(),
                                            static_cast<int>(texto.size()),
                                            nullptr, 0, nullptr, nullptr);
    if (tamanho <= 0) throw std::runtime_error("falha ao converter texto UTF-16 para UTF-8");
    std::string resultado(static_cast<size_t>(tamanho), '\0');
    WideCharToMultiByte(CP_UTF8, 0, texto.data(), static_cast<int>(texto.size()),
                        resultado.data(), tamanho, nullptr, nullptr);
    return resultado;
}
