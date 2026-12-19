#pragma once

#include <cstdint>
#include <string>
#include <thread>
#include <vector>

struct RespostaSimulada {
    int status = 200;
    std::string tipo_conteudo = "text/event-stream";
    std::vector<std::string> partes;
    unsigned int atraso_entre_partes_milissegundos = 0;
};

class ServidorTeste {
public:
    explicit ServidorTeste(RespostaSimulada resposta);
    ~ServidorTeste();

    ServidorTeste(const ServidorTeste&) = delete;
    ServidorTeste& operator=(const ServidorTeste&) = delete;

    unsigned short porta() const { return porta_; }
    std::string url_base() const;
    std::string ultima_requisicao();

private:
    RespostaSimulada resposta_;
    unsigned short porta_ = 0;
    std::uintptr_t escuta_ = static_cast<std::uintptr_t>(~0ull);
    std::string requisicao_recebida_;
    std::thread thread_;

    void atender();
};
