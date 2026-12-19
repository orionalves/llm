#include "analisador_sse.hpp"
#include <utility>

AnalisadorSse::AnalisadorSse(AoReceberEvento ao_receber_evento)
    : ao_receber_evento_(std::move(ao_receber_evento)) {}

void AnalisadorSse::consumir(const char* dados, size_t tamanho) {
    acumulado_.append(dados, tamanho);
    size_t inicio = 0;
    for (;;) {
        const size_t quebra = acumulado_.find('\n', inicio);
        if (quebra == std::string::npos) break;
        std::string linha = acumulado_.substr(inicio, quebra - inicio);
        if (!linha.empty() && linha.back() == '\r') linha.pop_back();
        processar_linha(linha);
        inicio = quebra + 1;
    }
    acumulado_.erase(0, inicio);
}

void AnalisadorSse::processar_linha(const std::string& linha) {
    if (linha.empty()) {
        emitir_evento();
        return;
    }
    if (linha.rfind("data:", 0) != 0) return;
    size_t inicio = 5;
    if (inicio < linha.size() && linha[inicio] == ' ') ++inicio;
    if (!dados_evento_.empty()) dados_evento_.push_back('\n');
    dados_evento_.append(linha, inicio, std::string::npos);
}

void AnalisadorSse::emitir_evento() {
    if (dados_evento_.empty()) return;
    const std::string evento = std::move(dados_evento_);
    dados_evento_.clear();
    ao_receber_evento_(evento);
}

void AnalisadorSse::finalizar() {
    if (!acumulado_.empty()) {
        std::string linha = std::move(acumulado_);
        acumulado_.clear();
        if (!linha.empty() && linha.back() == '\r') linha.pop_back();
        processar_linha(linha);
    }
    emitir_evento();
}
