#include "argumentos.hpp"
#include "texto_utf8.hpp"

Argumentos analisar_argumentos(int quantidade, wchar_t* valores[]) {
    Argumentos argumentos;
    bool apenas_pergunta = false;
    for (int i = 1; i < quantidade; ++i) {
        const std::string valor = texto_utf16_para_utf8(valores[i]);
        if (apenas_pergunta) {
            if (!argumentos.pergunta.empty()) argumentos.pergunta.push_back(' ');
            argumentos.pergunta += valor;
            continue;
        }
        if (valor == "--") {
            apenas_pergunta = true;
        } else if (valor == "--ajuda" || valor == "-h" || valor == "/?") {
            argumentos.mostrar_ajuda = true;
        } else if (valor == "--versao") {
            argumentos.mostrar_versao = true;
        } else if (valor == "--depurar") {
            argumentos.depurar = true;
        } else if (valor == "--interativo") {
            argumentos.interativo = true;
        } else if (valor == "--configuracao") {
            if (i + 1 >= quantidade) {
                throw ErroArgumento("--configuracao exige um caminho de arquivo");
            }
            argumentos.caminho_configuracao = texto_utf16_para_utf8(valores[++i]);
        } else if (valor.size() > 1 && valor[0] == '-') {
            throw ErroArgumento("opção desconhecida: " + valor);
        } else {
            if (!argumentos.pergunta.empty()) argumentos.pergunta.push_back(' ');
            argumentos.pergunta += valor;
        }
    }
    return argumentos;
}
