#include "configuracao_ambiente.hpp"
#include "configuracao_util.hpp"
#include "texto_utf8.hpp"
#include <utility>
#include <windows.h>

namespace {

std::string chave_de_variavel(const std::string& nome) {
    std::string chave = nome.substr(3);
    for (char& caractere : chave) {
        if (caractere >= 'A' && caractere <= 'Z') caractere = static_cast<char>(caractere + 32);
    }
    return chave;
}

}  // namespace

std::optional<std::string> obter_variavel_ambiente(const std::string& nome) {
    const std::wstring nome_amplo = texto_utf8_para_utf16(nome);
    const DWORD tamanho = GetEnvironmentVariableW(nome_amplo.c_str(), nullptr, 0);
    if (tamanho == 0) return std::nullopt;
    std::wstring valor(tamanho, L'\0');
    const DWORD lidos = GetEnvironmentVariableW(nome_amplo.c_str(), valor.data(), tamanho);
    if (lidos == 0 || lidos >= tamanho) return std::nullopt;
    valor.resize(lidos);
    return texto_utf16_para_utf8(valor);
}

void aplicar_variaveis_ambiente(Configuracao& configuracao) {
    static const char* const NOMES[] = {
        "IA_URL_BASE", "IA_CHAVE_API", "IA_MODELO", "IA_TEMPERATURA", "IA_MAXIMO_TOKENS",
        "IA_DIRETORIO_DOCUMENTOS", "IA_TRECHOS_RECUPERADOS", "IA_TAMANHO_MAXIMO_TRECHO",
        "IA_TEMPO_LIMITE_SEGUNDOS", "IA_INSTRUCAO_SISTEMA", "IA_DEPURAR"};
    bool chave_definida = false;
    bool url_definida = false;
    for (const char* nome : NOMES) {
        const std::optional<std::string> valor = obter_variavel_ambiente(nome);
        if (!valor) continue;
        const std::string texto_nome(nome);
        if (texto_nome == "IA_CHAVE_API") chave_definida = true;
        if (texto_nome == "IA_URL_BASE") url_definida = true;
        aplicar_propriedade(configuracao, chave_de_variavel(texto_nome), *valor,
                            "variável " + texto_nome);
    }
    if (!chave_definida) {
        const std::optional<std::string> valor = obter_variavel_ambiente("OPENAI_API_KEY");
        if (valor) configuracao.chave_api = *valor;
    }
    if (!url_definida) {
        const std::optional<std::string> valor = obter_variavel_ambiente("OPENAI_BASE_URL");
        if (valor) configuracao.url_base = *valor;
    }
}
