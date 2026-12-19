#include "indice_documentos.hpp"
#include "segmentacao.hpp"
#include "tokenizacao.hpp"
#include <algorithm>
#include <unordered_map>

void IndiceDocumentos::indexar_diretorio(const std::string& diretorio_utf8,
                                         int tamanho_maximo_trecho) {
    trechos_.clear();
    identificadores_.clear();
    frequencia_documental_.clear();
    tamanho_medio_ = 0.0;
    quantidade_documentos_ = 0;
    const std::vector<ArquivoTexto> arquivos = carregar_arquivos_texto(diretorio_utf8);
    for (const ArquivoTexto& arquivo : arquivos) {
        const size_t tamanho = static_cast<size_t>(tamanho_maximo_trecho);
        for (const std::string& texto : dividir_em_trechos(arquivo.conteudo, tamanho)) {
            adicionar_trecho(arquivo, texto);
        }
        ++quantidade_documentos_;
    }
    finalizar_estatisticas();
}

void IndiceDocumentos::adicionar_trecho(const ArquivoTexto& arquivo,
                                       const std::string& texto) {
    std::vector<std::string> tokens;
    tokenizar_texto(texto, tokens);
    if (tokens.empty()) return;
    std::unordered_map<std::string, uint32_t> contagem;
    contagem.reserve(tokens.size());
    for (const std::string& token : tokens) ++contagem[token];
    TrechoIndexado trecho;
    trecho.origem = arquivo.origem;
    trecho.texto = texto;
    trecho.quantidade_termos = static_cast<uint32_t>(tokens.size());
    trecho.frequencias.reserve(contagem.size());
    for (const auto& [termo, quantidade] : contagem) {
        const auto encontrado = identificadores_.find(termo);
        uint32_t identificador = 0;
        if (encontrado == identificadores_.end()) {
            identificador = static_cast<uint32_t>(frequencia_documental_.size());
            identificadores_.emplace(termo, identificador);
            frequencia_documental_.push_back(0);
        } else {
            identificador = encontrado->second;
        }
        ++frequencia_documental_[identificador];
        trecho.frequencias.emplace_back(identificador, quantidade);
    }
    std::sort(trecho.frequencias.begin(), trecho.frequencias.end());
    trechos_.push_back(std::move(trecho));
}

void IndiceDocumentos::finalizar_estatisticas() {
    if (trechos_.empty()) {
        tamanho_medio_ = 0.0;
        return;
    }
    uint64_t total = 0;
    for (const TrechoIndexado& trecho : trechos_) total += trecho.quantidade_termos;
    tamanho_medio_ = static_cast<double>(total) / static_cast<double>(trechos_.size());
}
