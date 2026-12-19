#pragma once

#include "configuracao.hpp"
#include <string>

std::string aparar_texto(const std::string& texto);
double texto_para_decimal(const std::string& texto, const std::string& origem);
int texto_para_inteiro(const std::string& texto, const std::string& origem);
bool texto_para_booleano(const std::string& texto, const std::string& origem);
void aplicar_propriedade(Configuracao& configuracao, const std::string& chave,
                         const std::string& valor, const std::string& origem);
