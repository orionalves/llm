#pragma once

#include "configuracao.hpp"
#include "indice_documentos.hpp"
#include "mensagem.hpp"
#include <string>
#include <vector>

std::string montar_instrucao_sistema(const Configuracao& configuracao,
                                     const std::vector<ResultadoBusca>& resultados);
std::vector<Mensagem> montar_mensagens_para_llm(const Configuracao& configuracao,
                                                const IndiceDocumentos& indice,
                                                const std::vector<Mensagem>& historico,
                                                const std::string& pergunta);
