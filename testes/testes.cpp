#include "testes.hpp"
#include <windows.h>
#include <iostream>
#include <stdexcept>

namespace {

void configurar_console_utf8_teste() {
    SetConsoleOutputCP(CP_UTF8);
}

}  // namespace

std::vector<CasoTeste>& casos_de_teste() {
    static std::vector<CasoTeste> casos;
    return casos;
}

void verificar(bool condicao, const std::string& mensagem, const char* arquivo, int linha) {
    if (condicao) return;
    throw std::runtime_error(std::string(arquivo) + ":" + std::to_string(linha) +
                             ": falhou: " + mensagem);
}

void verificar_texto(const std::string& atual, const std::string& esperado,
                     const char* arquivo, int linha) {
    if (atual == esperado) return;
    throw std::runtime_error(std::string(arquivo) + ":" + std::to_string(linha) +
                             ": esperado [" + esperado + "], obtido [" + atual + "]");
}

int main() {
    configurar_console_utf8_teste();
    int falhas = 0;
    for (const CasoTeste& caso : casos_de_teste()) {
        try {
            caso.executar();
            std::cout << "[ok] " << caso.nome << "\n";
        } catch (const std::exception& erro) {
            ++falhas;
            std::cout << "[falha] " << caso.nome << ": " << erro.what() << "\n";
        }
    }
    const size_t total = casos_de_teste().size();
    std::cout << (total - static_cast<size_t>(falhas)) << "/" << total
              << " testes passaram.\n";
    return falhas == 0 ? 0 : 1;
}
