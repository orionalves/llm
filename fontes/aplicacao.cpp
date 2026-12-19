#include "aplicacao.hpp"
#include "indicador_pensando.hpp"
#include "recuperacao.hpp"
#include <iostream>
#include <stdexcept>
#include <utility>

Aplicacao::Aplicacao(Configuracao configuracao)
    : configuracao_(std::move(configuracao)), cliente_(configuracao_) {}

void Aplicacao::recarregar_documentos() {
    if (configuracao_.diretorio_documentos.empty()) {
        throw std::runtime_error("diretorio_documentos não configurado");
    }
    indice_.indexar_diretorio(configuracao_.diretorio_documentos,
                             configuracao_.tamanho_maximo_trecho);
}

void Aplicacao::inicializar() {
    if (configuracao_.diretorio_documentos.empty()) return;
    std::cerr << "Indexando documentos em " << configuracao_.diretorio_documentos << "...\n";
    try {
        recarregar_documentos();
        std::cerr << "Base de conhecimento: " << indice_.quantidade_trechos() << " trechos de "
                  << indice_.quantidade_documentos() << " arquivos.\n";
    } catch (const std::exception& erro) {
        std::cerr << "Aviso: não foi possível indexar os documentos: " << erro.what() << "\n";
    }
}

std::string Aplicacao::enviar_pergunta(const std::string& pergunta, bool exibir_resposta) {
    const std::vector<Mensagem> mensagens =
        montar_mensagens_para_llm(configuracao_, indice_, historico_, pergunta);
    IndicadorPensando indicador(!configuracao_.depurar);
    bool aguardando_resposta = true;
    const auto ao_receber_texto = [&](const std::string& texto) {
        if (aguardando_resposta) {
            aguardando_resposta = false;
            indicador.parar();
        }
        if (!exibir_resposta) return;
        std::cout.write(texto.data(), static_cast<std::streamsize>(texto.size()));
        std::cout.flush();
    };
    const std::string resposta = cliente_.conversar(mensagens, ao_receber_texto);
    historico_.push_back({"user", pergunta});
    historico_.push_back({"assistant", resposta});
    return resposta;
}

int Aplicacao::executar_unica(const std::string& pergunta) {
    try {
        enviar_pergunta(pergunta, true);
        std::cout << '\n' << std::flush;
        return 0;
    } catch (const std::exception& erro) {
        std::cout << '\n';
        std::cerr << "Erro: " << erro.what() << "\n";
        return 1;
    }
}
