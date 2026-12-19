#pragma once

#include <functional>
#include <string>
#include <utility>
#include <vector>

struct CasoTeste {
    std::string nome;
    std::function<void()> executar;
};

std::vector<CasoTeste>& casos_de_teste();
void verificar(bool condicao, const std::string& mensagem, const char* arquivo, int linha);
void verificar_texto(const std::string& atual, const std::string& esperado,
                     const char* arquivo, int linha);

struct RegistradorTeste {
    RegistradorTeste(const char* nome, std::function<void()> executar) {
        casos_de_teste().push_back({nome, std::move(executar)});
    }
};

#define VERIFICAR(condicao) verificar((condicao), #condicao, __FILE__, __LINE__)
#define VERIFICAR_TEXTO(atual, esperado) \
    verificar_texto((atual), (esperado), __FILE__, __LINE__)
#define TESTE(nome)                                                        \
    static void nome();                                                    \
    static RegistradorTeste registrador_##nome(#nome, nome);               \
    static void nome()
