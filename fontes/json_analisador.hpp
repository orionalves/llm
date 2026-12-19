#pragma once

#include "json_valor.hpp"
#include <cstddef>
#include <stdexcept>
#include <string>

class ErroJson : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class AnalisadorJson {
public:
    ValorJson analisar(const std::string& texto);

private:
    const std::string* texto_ = nullptr;
    size_t posicao_ = 0;

    void ignorar_espacos();
    char espiar() const;
    ValorJson analisar_valor();
    ValorJson analisar_lista();
    ValorJson analisar_objeto();
    void analisar_literal(const char* literal);
    std::string analisar_cadeia();
    std::string analisar_escape();
};
