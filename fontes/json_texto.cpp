#include "json_analisador.hpp"
#include "json_unicode.hpp"

std::string AnalisadorJson::analisar_cadeia() {
    if (espiar() != '"') throw ErroJson("texto JSON sem aspas");
    ++posicao_;
    std::string resultado;
    while (posicao_ < texto_->size()) {
        const char caractere = (*texto_)[posicao_++];
        if (caractere == '"') return resultado;
        if (caractere == '\\') {
            resultado += analisar_escape();
            continue;
        }
        resultado.push_back(caractere);
    }
    throw ErroJson("texto JSON sem fechamento");
}

std::string AnalisadorJson::analisar_escape() {
    if (posicao_ >= texto_->size()) throw ErroJson("escape JSON incompleto");
    const char escape = (*texto_)[posicao_++];
    switch (escape) {
        case '"': return "\"";
        case '\\': return "\\";
        case '/': return "/";
        case 'b': return "\b";
        case 'f': return "\f";
        case 'n': return "\n";
        case 'r': return "\r";
        case 't': return "\t";
        case 'u': return decodificar_escape_unicode(*texto_, posicao_);
        default: throw ErroJson("escape JSON desconhecido");
    }
}
