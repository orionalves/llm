#pragma once

#include "arquivos_texto.hpp"
#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct TrechoIndexado {
    std::string origem;
    std::string texto;
    std::vector<std::pair<uint32_t, uint32_t>> frequencias;
    uint32_t quantidade_termos = 0;
};

struct ResultadoBusca {
    const TrechoIndexado* trecho = nullptr;
    double pontuacao = 0.0;
};

class IndiceDocumentos {
public:
    void indexar_diretorio(const std::string& diretorio_utf8, int tamanho_maximo_trecho);
    std::vector<ResultadoBusca> buscar(const std::string& consulta, size_t limite) const;

    size_t quantidade_trechos() const { return trechos_.size(); }
    size_t quantidade_documentos() const { return quantidade_documentos_; }

private:
    std::vector<TrechoIndexado> trechos_;
    std::unordered_map<std::string, uint32_t> identificadores_;
    std::vector<uint32_t> frequencia_documental_;
    double tamanho_medio_ = 0.0;
    size_t quantidade_documentos_ = 0;

    void adicionar_trecho(const ArquivoTexto& arquivo, const std::string& texto);
    void finalizar_estatisticas();
};
