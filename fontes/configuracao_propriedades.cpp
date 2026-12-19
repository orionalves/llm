#include "configuracao_util.hpp"

void aplicar_propriedade(Configuracao& configuracao, const std::string& chave,
                         const std::string& valor, const std::string& origem) {
    if (chave == "url_base") {
        configuracao.url_base = valor;
    } else if (chave == "chave_api") {
        configuracao.chave_api = valor;
    } else if (chave == "modelo") {
        configuracao.modelo = valor;
    } else if (chave == "temperatura") {
        configuracao.temperatura = texto_para_decimal(valor, origem);
    } else if (chave == "maximo_tokens") {
        configuracao.maximo_tokens = texto_para_inteiro(valor, origem);
    } else if (chave == "diretorio_documentos") {
        configuracao.diretorio_documentos = valor;
    } else if (chave == "trechos_recuperados") {
        configuracao.trechos_recuperados = texto_para_inteiro(valor, origem);
    } else if (chave == "tamanho_maximo_trecho") {
        configuracao.tamanho_maximo_trecho = texto_para_inteiro(valor, origem);
    } else if (chave == "tempo_limite_segundos") {
        const int segundos = texto_para_inteiro(valor, origem);
        if (segundos <= 0) {
            throw ErroConfiguracao("tempo_limite_segundos deve ser maior que zero: " + origem);
        }
        configuracao.tempo_limite_segundos = static_cast<unsigned int>(segundos);
    } else if (chave == "instrucao_sistema") {
        configuracao.instrucao_sistema = valor;
    } else if (chave == "depurar") {
        configuracao.depurar = texto_para_booleano(valor, origem);
    } else {
        throw ErroConfiguracao("propriedade desconhecida '" + chave + "' em " + origem);
    }
}
