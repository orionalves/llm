#include "json_analisador.hpp"
#include <utility>

ValorJson AnalisadorJson::analisar_lista() {
    ValorJson lista;
    lista.tipo = ValorJson::Tipo::Lista;
    ++posicao_;
    ignorar_espacos();
    if (espiar() == ']') {
        ++posicao_;
        return lista;
    }
    while (true) {
        lista.lista.push_back(analisar_valor());
        ignorar_espacos();
        const char separador = espiar();
        if (separador == ',') {
            ++posicao_;
            continue;
        }
        if (separador == ']') {
            ++posicao_;
            break;
        }
        throw ErroJson("lista JSON sem fechamento");
    }
    return lista;
}

ValorJson AnalisadorJson::analisar_objeto() {
    ValorJson objeto;
    objeto.tipo = ValorJson::Tipo::Objeto;
    ++posicao_;
    ignorar_espacos();
    if (espiar() == '}') {
        ++posicao_;
        return objeto;
    }
    while (true) {
        ignorar_espacos();
        if (espiar() != '"') throw ErroJson("objeto JSON sem chave");
        std::string chave = analisar_cadeia();
        ignorar_espacos();
        if (espiar() != ':') throw ErroJson("objeto JSON sem dois-pontos");
        ++posicao_;
        objeto.objeto.emplace(std::move(chave), analisar_valor());
        ignorar_espacos();
        const char separador = espiar();
        if (separador == ',') {
            ++posicao_;
            continue;
        }
        if (separador == '}') {
            ++posicao_;
            break;
        }
        throw ErroJson("objeto JSON sem fechamento");
    }
    return objeto;
}
