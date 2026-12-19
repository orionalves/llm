#include "texto_ajuda.hpp"
#include "versao.hpp"
#include <iostream>

void imprimir_ajuda() {
    std::cout
        << NOME_APLICACAO << " " << VERSAO_APLICACAO
        << " — protótipo nativo de conversa com LLM (com recuperação de documentos)\n\n"
        << "Uso:\n"
        << "  prototipo_ia [opções] [--] [pergunta...]\n\n"
        << "Sem pergunta, inicia o modo interativo. Se a entrada padrão for redirecionada,\n"
        << "lê a pergunta da entrada padrão e encerra.\n\n"
        << "Opções:\n"
        << "  -h, --ajuda           mostra esta ajuda\n"
        << "      --versao          mostra a versão\n"
        << "      --depurar         exibe a requisição e o status HTTP no stderr\n"
        << "      --interativo      força o modo interativo mesmo com entrada redirecionada\n"
        << "      --configuracao X  usa o arquivo de configuração X (padrão: configuracao.ini)\n\n"
        << "Configuração: variáveis de ambiente IA_* (ou OPENAI_API_KEY/OPENAI_BASE_URL)\n"
        << "sobrescrevem o arquivo configuracao.ini. Veja o README.md.\n";
}
