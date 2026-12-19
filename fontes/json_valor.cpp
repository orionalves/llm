#include "json_valor.hpp"

const ValorJson* ValorJson::membro(const std::string& chave) const {
    if (tipo != Tipo::Objeto) return nullptr;
    const auto encontrado = objeto.find(chave);
    return encontrado == objeto.end() ? nullptr : &encontrado->second;
}

const ValorJson* ValorJson::indice(size_t posicao) const {
    if (tipo != Tipo::Lista || posicao >= lista.size()) return nullptr;
    return &lista[posicao];
}

std::string ValorJson::texto_ou_vazio() const {
    return tipo == Tipo::Texto ? texto : std::string();
}
