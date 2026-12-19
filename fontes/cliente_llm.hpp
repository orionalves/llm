#pragma once

#include "configuracao.hpp"
#include "mensagem.hpp"
#include <functional>
#include <string>
#include <vector>

class ClienteLlm {
public:
    using AoReceberTexto = std::function<void(const std::string&)>;

    explicit ClienteLlm(Configuracao configuracao);

    std::string conversar(const std::vector<Mensagem>& mensagens,
                          const AoReceberTexto& ao_receber_texto) const;

private:
    Configuracao configuracao_;
};
