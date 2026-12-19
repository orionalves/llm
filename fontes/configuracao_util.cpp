#include "configuracao_util.hpp"
#include <cerrno>
#include <charconv>
#include <cmath>
#include <cstdlib>

std::string aparar_texto(const std::string& texto) {
    const size_t inicio = texto.find_first_not_of(" \t\r\n");
    if (inicio == std::string::npos) return {};
    const size_t fim = texto.find_last_not_of(" \t\r\n");
    return texto.substr(inicio, fim - inicio + 1);
}

double texto_para_decimal(const std::string& texto, const std::string& origem) {
    if (texto.empty()) throw ErroConfiguracao("valor decimal vazio para " + origem);
    char* fim = nullptr;
    const double valor = std::strtod(texto.c_str(), &fim);
    if (fim != texto.c_str() + texto.size() || !std::isfinite(valor)) {
        throw ErroConfiguracao("valor decimal inválido para " + origem + ": " + texto);
    }
    return valor;
}

int texto_para_inteiro(const std::string& texto, const std::string& origem) {
    int valor = 0;
    const char* const inicio = texto.data();
    const char* const fim = inicio + texto.size();
    const auto resultado = std::from_chars(inicio, fim, valor);
    if (resultado.ec != std::errc() || resultado.ptr != fim) {
        throw ErroConfiguracao("valor inteiro inválido para " + origem + ": " + texto);
    }
    return valor;
}

bool texto_para_booleano(const std::string& texto, const std::string& origem) {
    std::string minusculo = texto;
    for (char& caractere : minusculo) {
        if (caractere >= 'A' && caractere <= 'Z') caractere = static_cast<char>(caractere + 32);
    }
    for (const char* verdadeiro : {"1", "true", "sim", "on", "verdadeiro"}) {
        if (minusculo == verdadeiro) return true;
    }
    for (const char* falso : {"0", "false", "nao", "não", "off", "falso"}) {
        if (minusculo == falso) return false;
    }
    throw ErroConfiguracao("valor booleano inválido para " + origem + ": " + texto);
}

std::string Configuracao::endpoint_chat() const {
    std::string base = url_base;
    while (!base.empty() && base.back() == '/') base.pop_back();
    static constexpr const char* SUFIXO = "/chat/completions";
    const std::string sufixo(SUFIXO);
    if (base.size() >= sufixo.size() &&
        base.compare(base.size() - sufixo.size(), sufixo.size(), sufixo) == 0) {
        return base;
    }
    return base + sufixo;
}
