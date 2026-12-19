#include "configuracao.hpp"
#include "configuracao_arquivo.hpp"
#include "testes.hpp"
#include <filesystem>
#include <fstream>
#include <string>

namespace {

std::filesystem::path criar_arquivo_de_configuracao(const std::string& conteudo) {
    const std::filesystem::path caminho =
        std::filesystem::temp_directory_path() / "prototipo_ia_teste_configuracao.ini";
    std::ofstream arquivo(caminho, std::ios::binary);
    arquivo << conteudo;
    return caminho;
}

void remover_arquivo_de_configuracao() {
    std::error_code erro;
    std::filesystem::remove(
        std::filesystem::temp_directory_path() / "prototipo_ia_teste_configuracao.ini", erro);
}

}  // namespace

TESTE(configuracao_endpoint_chat) {
    Configuracao configuracao;
    configuracao.url_base = "https://api.openai.com/v1";
    VERIFICAR_TEXTO(configuracao.endpoint_chat(),
                    "https://api.openai.com/v1/chat/completions");
    configuracao.url_base = "http://localhost:11434/v1/";
    VERIFICAR_TEXTO(configuracao.endpoint_chat(),
                    "http://localhost:11434/v1/chat/completions");
    configuracao.url_base = "https://exemplo.com/v1/chat/completions";
    VERIFICAR_TEXTO(configuracao.endpoint_chat(),
                    "https://exemplo.com/v1/chat/completions");
}

TESTE(configuracao_le_arquivo_com_bom_e_comentarios) {
    const std::filesystem::path caminho = criar_arquivo_de_configuracao(
        "\xEF\xBB\xBF# comentário\n"
        "modelo = \"modelo-do-arquivo\"\n"
        "; outro comentário\n"
        "temperatura = 0.5\n"
        "maximo_tokens = 256\n"
        "depurar = sim\n"
        "instrucao_sistema = Responda de forma curta.\n");
    Configuracao configuracao;
    VERIFICAR(aplicar_arquivo_configuracao(configuracao, caminho.string()));
    VERIFICAR_TEXTO(configuracao.modelo, "modelo-do-arquivo");
    VERIFICAR(configuracao.temperatura == 0.5);
    VERIFICAR(configuracao.maximo_tokens == 256);
    VERIFICAR(configuracao.depurar);
    VERIFICAR_TEXTO(configuracao.instrucao_sistema, "Responda de forma curta.");
    VERIFICAR(!aplicar_arquivo_configuracao(configuracao, caminho.string() + ".ausente"));
    remover_arquivo_de_configuracao();
}

TESTE(configuracao_relata_arquivo_invalido) {
    Configuracao configuracao;
    bool lancou = false;
    try {
        aplicar_arquivo_configuracao(configuracao, criar_arquivo_de_configuracao(
            "linha sem igual\n").string());
    } catch (const ErroConfiguracao&) {
        lancou = true;
    }
    VERIFICAR(lancou);
    lancou = false;
    try {
        aplicar_arquivo_configuracao(configuracao, criar_arquivo_de_configuracao(
            "propriedade_desconhecida = 1\n").string());
    } catch (const ErroConfiguracao&) {
        lancou = true;
    }
    VERIFICAR(lancou);
    remover_arquivo_de_configuracao();
    lancou = false;
    try {
        Configuracao invalida;
        invalida.tamanho_maximo_trecho = 10;
        validar_configuracao(invalida);
    } catch (const ErroConfiguracao&) {
        lancou = true;
    }
    VERIFICAR(lancou);
}
