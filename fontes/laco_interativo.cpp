#include "aplicacao.hpp"
#include "configuracao_util.hpp"
#include "texto_utf8.hpp"
#include "versao.hpp"
#include <iostream>
#include <string>

void Aplicacao::mostrar_comandos() const {
    std::cout << "Comandos disponíveis:\n"
              << "  /ajuda       mostra esta mensagem\n"
              << "  /limpar      apaga o histórico da conversa\n"
              << "  /recarregar  recarrega a base de conhecimento\n"
              << "  /sair        encerra o programa\n"
              << "Digite uma pergunta e pressione Enter. Ctrl+Z e Enter também encerram.\n";
}

int Aplicacao::executar_interativa() {
    std::cout << NOME_APLICACAO << " " << VERSAO_APLICACAO
              << " — digite /ajuda para ver os comandos.\n";
    std::string linha;
    for (;;) {
        std::cout << "Você> " << std::flush;
        if (!std::getline(std::cin, linha)) {
            std::cout << "\n";
            break;
        }
        if (!linha.empty() && linha.back() == '\r') linha.pop_back();
        remover_bom_utf8(linha);
        const std::string pergunta = aparar_texto(linha);
        if (pergunta.empty()) continue;
        if (pergunta.front() == '/') {
            if (pergunta == "/sair" || pergunta == "/quit") break;
            if (pergunta == "/ajuda") {
                mostrar_comandos();
            } else if (pergunta == "/limpar") {
                historico_.clear();
                std::cout << "Histórico limpo.\n";
            } else if (pergunta == "/recarregar") {
                try {
                    recarregar_documentos();
                    std::cout << "Base recarregada: " << indice_.quantidade_trechos()
                              << " trechos.\n";
                } catch (const std::exception& erro) {
                    std::cout << "Erro: " << erro.what() << "\n";
                }
            } else {
                std::cout << "Comando desconhecido. Use /ajuda.\n";
            }
            continue;
        }
        std::cout << "IA> " << std::flush;
        try {
            enviar_pergunta(pergunta, true);
            std::cout << "\n";
        } catch (const std::exception& erro) {
            std::cout << "\nErro: " << erro.what() << "\n";
        }
    }
    return 0;
}
