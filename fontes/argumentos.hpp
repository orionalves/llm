#pragma once

#include <stdexcept>
#include <string>

class ErroArgumento : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

struct Argumentos {
    bool mostrar_ajuda = false;
    bool mostrar_versao = false;
    bool depurar = false;
    bool interativo = false;
    std::string caminho_configuracao;
    std::string pergunta;
};

Argumentos analisar_argumentos(int quantidade, wchar_t* valores[]);
