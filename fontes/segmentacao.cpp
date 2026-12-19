#include "segmentacao.hpp"
#include <algorithm>

namespace {

std::string normalizar_quebras(const std::string& texto) {
    std::string resultado;
    resultado.reserve(texto.size());
    for (size_t i = 0; i < texto.size(); ++i) {
        if (texto[i] == '\r') {
            if (i + 1 < texto.size() && texto[i + 1] == '\n') ++i;
            resultado.push_back('\n');
        } else {
            resultado.push_back(texto[i]);
        }
    }
    return resultado;
}

bool e_espaco(unsigned char caractere) {
    return caractere == ' ' || caractere == '\n' || caractere == '\t' || caractere == '\r';
}

std::string aparar_trecho(const std::string& texto, size_t inicio, size_t fim) {
    while (inicio < fim && e_espaco(static_cast<unsigned char>(texto[inicio]))) ++inicio;
    while (fim > inicio && e_espaco(static_cast<unsigned char>(texto[fim - 1]))) --fim;
    return texto.substr(inicio, fim - inicio);
}

}  // namespace

std::vector<std::string> dividir_em_trechos(const std::string& texto_original,
                                            size_t tamanho_maximo) {
    const std::string texto = normalizar_quebras(texto_original);
    std::vector<std::string> trechos;
    size_t inicio = 0;
    while (inicio < texto.size()) {
        while (inicio < texto.size() &&
               e_espaco(static_cast<unsigned char>(texto[inicio]))) {
            ++inicio;
        }
        if (inicio >= texto.size()) break;
        size_t fim = std::min(inicio + tamanho_maximo, texto.size());
        if (fim < texto.size()) {
            const size_t minimo = inicio + tamanho_maximo * 3 / 4;
            size_t corte = texto.rfind("\n\n", fim);
            if (corte == std::string::npos || corte < minimo) corte = texto.rfind('\n', fim);
            if (corte == std::string::npos || corte < minimo) corte = texto.rfind(' ', fim);
            if (corte != std::string::npos && corte >= minimo) fim = corte;
            while (fim > inicio && fim < texto.size() &&
                   (static_cast<unsigned char>(texto[fim]) & 0xC0) == 0x80) {
                --fim;
            }
        }
        std::string trecho = aparar_trecho(texto, inicio, fim);
        if (!trecho.empty()) trechos.push_back(std::move(trecho));
        inicio = fim > inicio ? fim : inicio + 1;
    }
    return trechos;
}
