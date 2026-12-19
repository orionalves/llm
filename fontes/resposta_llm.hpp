#pragma once

#include <stdexcept>
#include <string>
#include <string_view>

class ErroRespostaLlm : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

std::string extrair_conteudo_evento(std::string_view evento_json);
std::string extrair_conteudo_resposta(const std::string& corpo_json);
std::string extrair_mensagem_erro(const std::string& corpo_json);
