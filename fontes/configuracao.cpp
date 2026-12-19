#include "configuracao.hpp"
#include "configuracao_ambiente.hpp"
#include "configuracao_arquivo.hpp"
#include <cmath>
#include <optional>

Configuracao carregar_configuracao(const std::string& caminho_arquivo) {
    Configuracao configuracao;
    std::string caminho = caminho_arquivo;
    if (caminho.empty()) {
        const std::optional<std::string> caminho_ambiente =
            obter_variavel_ambiente("IA_ARQUIVO_CONFIGURACAO");
        caminho = caminho_ambiente.value_or("configuracao.ini");
    }
    aplicar_arquivo_configuracao(configuracao, caminho);
    aplicar_variaveis_ambiente(configuracao);
    validar_configuracao(configuracao);
    return configuracao;
}

void validar_configuracao(const Configuracao& configuracao) {
    if (configuracao.url_base.empty()) {
        throw ErroConfiguracao("url_base não pode ficar vazia");
    }
    if (configuracao.modelo.empty()) {
        throw ErroConfiguracao("modelo não pode ficar vazio");
    }
    if (!std::isfinite(configuracao.temperatura) || configuracao.temperatura < 0.0) {
        throw ErroConfiguracao("temperatura deve ser um número maior ou igual a zero");
    }
    if (configuracao.maximo_tokens < 0) {
        throw ErroConfiguracao("maximo_tokens não pode ser negativo");
    }
    if (configuracao.trechos_recuperados < 0) {
        throw ErroConfiguracao("trechos_recuperados não pode ser negativo");
    }
    if (configuracao.tamanho_maximo_trecho < 200) {
        throw ErroConfiguracao("tamanho_maximo_trecho deve ser pelo menos 200");
    }
    if (configuracao.tempo_limite_segundos == 0) {
        throw ErroConfiguracao("tempo_limite_segundos deve ser maior que zero");
    }
}
