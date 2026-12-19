#pragma once

#include <string>
#include <unordered_map>
#include <vector>

struct ValorJson {
    enum class Tipo { Nulo, Booleano, Numero, Texto, Lista, Objeto };

    Tipo tipo = Tipo::Nulo;
    bool booleano = false;
    double numero = 0.0;
    std::string texto;
    std::vector<ValorJson> lista;
    std::unordered_map<std::string, ValorJson> objeto;

    const ValorJson* membro(const std::string& chave) const;
    const ValorJson* indice(size_t posicao) const;
    std::string texto_ou_vazio() const;
};
