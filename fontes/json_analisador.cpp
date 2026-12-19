#include "json_analisador.hpp"
#include <cstdlib>

ValorJson AnalisadorJson::analisar(const std::string& texto) {
    texto_ = &texto;
    posicao_ = 0;
    ValorJson valor = analisar_valor();
    ignorar_espacos();
    if (posicao_ != texto.size()) throw ErroJson("conteúdo inesperado após o JSON");
    return valor;
}

void AnalisadorJson::ignorar_espacos() {
    while (posicao_ < texto_->size()) {
        const char caractere = (*texto_)[posicao_];
        if (caractere != ' ' && caractere != '\n' && caractere != '\r' && caractere != '\t') break;
        ++posicao_;
    }
}

char AnalisadorJson::espiar() const {
    return posicao_ < texto_->size() ? (*texto_)[posicao_] : '\0';
}

void AnalisadorJson::analisar_literal(const char* literal) {
    const std::string esperado(literal);
    if (texto_->compare(posicao_, esperado.size(), esperado) != 0) {
        throw ErroJson("literal JSON inválido");
    }
    posicao_ += esperado.size();
}

ValorJson AnalisadorJson::analisar_valor() {
    ignorar_espacos();
    const char caractere = espiar();
    if (caractere == '{') return analisar_objeto();
    if (caractere == '[') return analisar_lista();
    if (caractere == '"') {
        ValorJson valor;
        valor.tipo = ValorJson::Tipo::Texto;
        valor.texto = analisar_cadeia();
        return valor;
    }
    if (caractere == 't' || caractere == 'f') {
        analisar_literal(caractere == 't' ? "true" : "false");
        ValorJson valor;
        valor.tipo = ValorJson::Tipo::Booleano;
        valor.booleano = caractere == 't';
        return valor;
    }
    if (caractere == 'n') {
        analisar_literal("null");
        return ValorJson{};
    }
    if (caractere == '-' || (caractere >= '0' && caractere <= '9')) {
        const char* inicio = texto_->c_str() + posicao_;
        char* fim = nullptr;
        const double numero = std::strtod(inicio, &fim);
        if (fim == inicio) throw ErroJson("número JSON inválido");
        posicao_ = static_cast<size_t>(fim - texto_->c_str());
        ValorJson valor;
        valor.tipo = ValorJson::Tipo::Numero;
        valor.numero = numero;
        return valor;
    }
    throw ErroJson("valor JSON inválido");
}
