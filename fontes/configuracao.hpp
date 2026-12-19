#pragma once

#include <stdexcept>
#include <string>

class ErroConfiguracao : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

struct Configuracao {
    std::string url_base = "https://api.openai.com/v1";
    std::string chave_api;
    std::string modelo = "gpt-4o-mini";
    double temperatura = 0.2;
    int maximo_tokens = 1024;
    std::string diretorio_documentos;
    int trechos_recuperados = 4;
    int tamanho_maximo_trecho = 1200;
    unsigned int tempo_limite_segundos = 120;
    std::string instrucao_sistema =
        "Você é um assistente útil e responde em português do Brasil.";
    bool depurar = false;

    std::string endpoint_chat() const;
};

Configuracao carregar_configuracao(const std::string& caminho_arquivo);
void validar_configuracao(const Configuracao& configuracao);
