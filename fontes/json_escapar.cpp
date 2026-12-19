#include "json_escapar.hpp"

void adicionar_texto_json(std::string& destino, const std::string& texto) {
    static constexpr char HEXADECIMAIS[] = "0123456789abcdef";
    destino.push_back('"');
    for (const unsigned char caractere : texto) {
        switch (caractere) {
            case '"': destino += "\\\""; break;
            case '\\': destino += "\\\\"; break;
            case '\b': destino += "\\b"; break;
            case '\f': destino += "\\f"; break;
            case '\n': destino += "\\n"; break;
            case '\r': destino += "\\r"; break;
            case '\t': destino += "\\t"; break;
            default:
                if (caractere < 0x20) {
                    destino += "\\u00";
                    destino.push_back(HEXADECIMAIS[caractere >> 4]);
                    destino.push_back(HEXADECIMAIS[caractere & 0x0F]);
                } else {
                    destino.push_back(static_cast<char>(caractere));
                }
        }
    }
    destino.push_back('"');
}

std::string escapar_texto_json(const std::string& texto) {
    std::string resultado;
    resultado.reserve(texto.size() + 2);
    adicionar_texto_json(resultado, texto);
    return resultado;
}
