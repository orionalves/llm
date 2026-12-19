#include "aplicacao.hpp"
#include "argumentos.hpp"
#include "configuracao.hpp"
#include "configuracao_util.hpp"
#include "console_utf8.hpp"
#include "texto_ajuda.hpp"
#include "texto_utf8.hpp"
#include "versao.hpp"
#include <iostream>
#include <iterator>
#include <string>
#include <windows.h>

namespace {

bool entrada_e_console() {
    DWORD modo = 0;
    return GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &modo) != 0;
}

std::string ler_entrada_redirecionada() {
    return std::string(std::istreambuf_iterator<char>(std::cin),
                       std::istreambuf_iterator<char>());
}

}  // namespace

int wmain(int quantidade, wchar_t* valores[]) {
    configurar_console_utf8();
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    try {
        const Argumentos argumentos = analisar_argumentos(quantidade, valores);
        if (argumentos.mostrar_ajuda) {
            imprimir_ajuda();
            return 0;
        }
        if (argumentos.mostrar_versao) {
            std::cout << NOME_APLICACAO << " " << VERSAO_APLICACAO << "\n";
            return 0;
        }
        Configuracao configuracao = carregar_configuracao(argumentos.caminho_configuracao);
        if (argumentos.depurar) configuracao.depurar = true;
        Aplicacao aplicacao(configuracao);
        aplicacao.inicializar();
        if (!argumentos.interativo && !argumentos.pergunta.empty()) {
            return aplicacao.executar_unica(argumentos.pergunta);
        }
        if (!argumentos.interativo && !entrada_e_console()) {
            std::string pergunta = ler_entrada_redirecionada();
            remover_bom_utf8(pergunta);
            pergunta = aparar_texto(pergunta);
            if (pergunta.empty()) {
                std::cerr << "Nenhuma pergunta recebida pela entrada padrão.\n";
                return 2;
            }
            return aplicacao.executar_unica(pergunta);
        }
        return aplicacao.executar_interativa();
    } catch (const std::exception& erro) {
        std::cerr << "Erro: " << erro.what() << "\n";
        return 1;
    }
}
