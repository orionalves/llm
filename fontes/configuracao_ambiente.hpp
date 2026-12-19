#pragma once

#include "configuracao.hpp"
#include <optional>
#include <string>

std::optional<std::string> obter_variavel_ambiente(const std::string& nome);
void aplicar_variaveis_ambiente(Configuracao& configuracao);
