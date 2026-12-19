#include "configuracao_arquivo.hpp"
#include "arquivo_util.hpp"
#include "configuracao_util.hpp"
#include "texto_utf8.hpp"
#include <filesystem>
#include <fstream>

bool aplicar_arquivo_configuracao(Configuracao& configuracao, const std::string& caminho_utf8) {
    const std::filesystem::path caminho = caminho_de_texto_utf8(caminho_utf8);
    std::error_code erro;
    if (!std::filesystem::exists(caminho, erro)) return false;
    std::ifstream arquivo(caminho);
    if (!arquivo) {
        throw ErroConfiguracao("não foi possível abrir o arquivo de configuração: " + caminho_utf8);
    }
    std::string linha;
    int numero_linha = 0;
    while (std::getline(arquivo, linha)) {
        ++numero_linha;
        if (!linha.empty() && linha.back() == '\r') linha.pop_back();
        remover_bom_utf8(linha);
        const std::string conteudo = aparar_texto(linha);
        if (conteudo.empty() || conteudo[0] == '#' || conteudo[0] == ';') continue;
        const size_t separador = conteudo.find('=');
        if (separador == std::string::npos) {
            throw ErroConfiguracao(
                "linha " + std::to_string(numero_linha) + " inválida em " + caminho_utf8);
        }
        const std::string chave = aparar_texto(conteudo.substr(0, separador));
        std::string valor = aparar_texto(conteudo.substr(separador + 1));
        if (valor.size() >= 2 &&
            ((valor.front() == '"' && valor.back() == '"') ||
             (valor.front() == '\'' && valor.back() == '\''))) {
            valor = valor.substr(1, valor.size() - 2);
        }
        const std::string origem =
            "arquivo " + caminho_utf8 + " (linha " + std::to_string(numero_linha) + ")";
        aplicar_propriedade(configuracao, chave, valor, origem);
    }
    return true;
}
