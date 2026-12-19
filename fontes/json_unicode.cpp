#include "json_unicode.hpp"
#include "json_analisador.hpp"

namespace {

void acrescentar_utf8(std::string& destino, unsigned int ponto) {
    if (ponto <= 0x7F) {
        destino.push_back(static_cast<char>(ponto));
    } else if (ponto <= 0x7FF) {
        destino.push_back(static_cast<char>(0xC0 | (ponto >> 6)));
        destino.push_back(static_cast<char>(0x80 | (ponto & 0x3F)));
    } else if (ponto <= 0xFFFF) {
        destino.push_back(static_cast<char>(0xE0 | (ponto >> 12)));
        destino.push_back(static_cast<char>(0x80 | ((ponto >> 6) & 0x3F)));
        destino.push_back(static_cast<char>(0x80 | (ponto & 0x3F)));
    } else {
        destino.push_back(static_cast<char>(0xF0 | (ponto >> 18)));
        destino.push_back(static_cast<char>(0x80 | ((ponto >> 12) & 0x3F)));
        destino.push_back(static_cast<char>(0x80 | ((ponto >> 6) & 0x3F)));
        destino.push_back(static_cast<char>(0x80 | (ponto & 0x3F)));
    }
}

unsigned int ler_hexadecimal(const std::string& texto, size_t posicao) {
    if (posicao + 4 > texto.size()) throw ErroJson("escape unicode incompleto");
    unsigned int valor = 0;
    for (size_t i = 0; i < 4; ++i) {
        const char caractere = texto[posicao + i];
        valor <<= 4;
        if (caractere >= '0' && caractere <= '9') {
            valor |= static_cast<unsigned int>(caractere - '0');
        } else if (caractere >= 'a' && caractere <= 'f') {
            valor |= static_cast<unsigned int>(caractere - 'a' + 10);
        } else if (caractere >= 'A' && caractere <= 'F') {
            valor |= static_cast<unsigned int>(caractere - 'A' + 10);
        } else {
            throw ErroJson("escape unicode inválido");
        }
    }
    return valor;
}

}  // namespace

std::string decodificar_escape_unicode(const std::string& texto, size_t& posicao) {
    unsigned int ponto = ler_hexadecimal(texto, posicao);
    posicao += 4;
    if (ponto >= 0xD800 && ponto <= 0xDBFF) {
        if (posicao + 6 <= texto.size() && texto[posicao] == '\\' && texto[posicao + 1] == 'u') {
            const unsigned int segundo = ler_hexadecimal(texto, posicao + 2);
            if (segundo >= 0xDC00 && segundo <= 0xDFFF) {
                ponto = 0x10000 + ((ponto - 0xD800) << 10) + (segundo - 0xDC00);
                posicao += 6;
            }
        }
    }
    std::string resultado;
    acrescentar_utf8(resultado, ponto);
    return resultado;
}
