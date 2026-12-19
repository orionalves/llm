#pragma once

#include <cstddef>
#include <functional>
#include <stdexcept>
#include <string>

class ErroHttp : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

struct RequisicaoHttp {
    std::string metodo = "POST";
    std::string endereco;
    std::string cabecalhos;
    std::string corpo;
    unsigned int tempo_limite_segundos = 120;
};

struct RespostaHttp {
    unsigned long status = 0;
    std::string tipo_conteudo;
};

using AoReceberBlocoHttp = std::function<void(const RespostaHttp&, const char*, size_t)>;

RespostaHttp enviar_requisicao_http_streaming(const RequisicaoHttp& requisicao,
                                              const AoReceberBlocoHttp& ao_receber_bloco);
