#include "arquivos_texto.hpp"
#include "arquivo_util.hpp"
#include "texto_utf8.hpp"
#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>

namespace {

constexpr std::uintmax_t TAMANHO_MAXIMO_ARQUIVO = 4 * 1024 * 1024;

std::string extensao_minuscula(const std::filesystem::path& caminho) {
    std::string extensao = texto_de_caminho_utf8(caminho.extension());
    for (char& caractere : extensao) {
        if (caractere >= 'A' && caractere <= 'Z') caractere = static_cast<char>(caractere + 32);
    }
    return extensao;
}

bool e_arquivo_de_texto(const std::filesystem::path& caminho) {
    std::error_code erro;
    if (!std::filesystem::is_regular_file(caminho, erro) || erro) return false;
    const std::uintmax_t tamanho = std::filesystem::file_size(caminho, erro);
    if (erro || tamanho == 0 || tamanho > TAMANHO_MAXIMO_ARQUIVO) return false;
    const std::string extensao = extensao_minuscula(caminho);
    return extensao == ".txt" || extensao == ".md" || extensao == ".markdown";
}

std::string ler_arquivo_inteiro(const std::filesystem::path& caminho) {
    std::ifstream arquivo(caminho, std::ios::binary);
    if (!arquivo) return {};
    std::istreambuf_iterator<char> inicio(arquivo);
    std::istreambuf_iterator<char> fim;
    std::string conteudo(inicio, fim);
    remover_bom_utf8(conteudo);
    return conteudo;
}

}  // namespace

std::vector<ArquivoTexto> carregar_arquivos_texto(const std::string& diretorio_utf8) {
    const std::filesystem::path raiz = caminho_de_texto_utf8(diretorio_utf8);
    std::error_code erro;
    if (!std::filesystem::is_directory(raiz, erro) || erro) {
        throw std::runtime_error("diretório de documentos não encontrado: " + diretorio_utf8);
    }
    std::vector<std::filesystem::path> caminhos;
    const auto opcoes = std::filesystem::directory_options::skip_permission_denied;
    for (std::filesystem::recursive_directory_iterator it(raiz, opcoes, erro), fim;
         it != fim; it.increment(erro)) {
        if (erro) {
            erro.clear();
            continue;
        }
        if (e_arquivo_de_texto(it->path())) caminhos.push_back(it->path());
    }
    std::sort(caminhos.begin(), caminhos.end());
    std::vector<ArquivoTexto> arquivos;
    arquivos.reserve(caminhos.size());
    for (const std::filesystem::path& caminho : caminhos) {
        std::string conteudo = ler_arquivo_inteiro(caminho);
        if (conteudo.empty()) continue;
        arquivos.push_back({texto_de_caminho_utf8(caminho), std::move(conteudo)});
    }
    return arquivos;
}
