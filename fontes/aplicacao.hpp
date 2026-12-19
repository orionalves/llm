#pragma once

#include "cliente_llm.hpp"
#include "configuracao.hpp"
#include "indice_documentos.hpp"
#include "mensagem.hpp"
#include <string>
#include <vector>

class Aplicacao {
public:
    explicit Aplicacao(Configuracao configuracao);

    void inicializar();
    std::string enviar_pergunta(const std::string& pergunta, bool exibir_resposta);
    int executar_unica(const std::string& pergunta);
    int executar_interativa();

private:
    Configuracao configuracao_;
    ClienteLlm cliente_;
    IndiceDocumentos indice_;
    std::vector<Mensagem> historico_;

    void recarregar_documentos();
    void mostrar_comandos() const;
};
