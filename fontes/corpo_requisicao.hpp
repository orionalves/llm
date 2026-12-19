#pragma once

#include "configuracao.hpp"
#include "mensagem.hpp"
#include <string>
#include <vector>

std::string montar_corpo_requisicao(const Configuracao& configuracao,
                                    const std::vector<Mensagem>& mensagens);
