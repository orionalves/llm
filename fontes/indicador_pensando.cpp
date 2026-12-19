#include "indicador_pensando.hpp"
#include <chrono>
#include <iostream>
#include <string>
#include <system_error>
#include <windows.h>

namespace {

constexpr const char* QUADROS[] = {"⠋", "⠙", "⠹", "⠸", "⠼", "⠴", "⠦", "⠧", "⠇", "⠏"};
constexpr int QUANTIDADE_QUADROS = 10;
constexpr int LARGURA_EM_COLUNAS = 13;
constexpr const char* SUFIXO = " Pensando...";

// Redirecionamentos não devem receber a animação.
bool saida_de_erro_e_console() {
    DWORD modo = 0;
    return GetConsoleMode(GetStdHandle(STD_ERROR_HANDLE), &modo) != 0;
}

void escrever_no_console(const std::string& texto) {
    std::cerr << texto << std::flush;
}

}  // namespace

IndicadorPensando::IndicadorPensando(bool habilitado, int intervalo_milissegundos) {
    if (!habilitado || !saida_de_erro_e_console()) return;
    try {
        fluxo_ = std::thread(&IndicadorPensando::animar, this, intervalo_milissegundos);
    } catch (const std::system_error&) {
    }
}

IndicadorPensando::~IndicadorPensando() {
    parar();
}

void IndicadorPensando::parar() {
    {
        std::lock_guard<std::mutex> trava(trava_);
        parado_ = true;
    }
    condicao_.notify_all();
    if (fluxo_.joinable()) fluxo_.join();
}

void IndicadorPensando::animar(int intervalo_milissegundos) {
    std::unique_lock<std::mutex> trava(trava_);
    int quadro = 0;
    while (!parado_) {
        std::string texto = std::string(QUADROS[quadro]) + SUFIXO;
        if (visivel_) texto = std::string(LARGURA_EM_COLUNAS, '\b') + texto;
        escrever_no_console(texto);
        visivel_ = true;
        quadro = (quadro + 1) % QUANTIDADE_QUADROS;
        condicao_.wait_for(trava, std::chrono::milliseconds(intervalo_milissegundos),
                           [this] { return parado_; });
    }
    apagar();
}

void IndicadorPensando::apagar() {
    if (!visivel_) return;
    const std::string espacos(LARGURA_EM_COLUNAS, ' ');
    escrever_no_console(std::string(LARGURA_EM_COLUNAS, '\b') + espacos +
                        std::string(LARGURA_EM_COLUNAS, '\b'));
    visivel_ = false;
}
