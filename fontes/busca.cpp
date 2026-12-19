#include "indice_documentos.hpp"
#include "tokenizacao.hpp"
#include <algorithm>
#include <cmath>

namespace {

constexpr double PESO_K1 = 1.5;
constexpr double PESO_B = 0.75;

uint32_t frequencia_no_trecho(const TrechoIndexado& trecho, uint32_t identificador) {
    const auto encontrado = std::lower_bound(
        trecho.frequencias.begin(), trecho.frequencias.end(), identificador,
        [](const std::pair<uint32_t, uint32_t>& item, uint32_t valor) {
            return item.first < valor;
        });
    if (encontrado == trecho.frequencias.end() || encontrado->first != identificador) return 0;
    return encontrado->second;
}

}  // namespace

std::vector<ResultadoBusca> IndiceDocumentos::buscar(const std::string& consulta,
                                                     size_t limite) const {
    std::vector<ResultadoBusca> resultados;
    if (limite == 0 || trechos_.empty() || tamanho_medio_ <= 0.0) return resultados;
    std::vector<std::string> tokens;
    tokenizar_texto(consulta, tokens);
    std::vector<uint32_t> identificadores_consulta;
    for (const std::string& token : tokens) {
        const auto encontrado = identificadores_.find(token);
        if (encontrado != identificadores_.end()) {
            identificadores_consulta.push_back(encontrado->second);
        }
    }
    std::sort(identificadores_consulta.begin(), identificadores_consulta.end());
    identificadores_consulta.erase(
        std::unique(identificadores_consulta.begin(), identificadores_consulta.end()),
        identificadores_consulta.end());
    if (identificadores_consulta.empty()) return resultados;
    const double total_trechos = static_cast<double>(trechos_.size());
    std::vector<double> pontuacoes(trechos_.size(), 0.0);
    for (const uint32_t identificador : identificadores_consulta) {
        const double frequencia_documental =
            static_cast<double>(frequencia_documental_[identificador]);
        const double idf = std::log(
            1.0 + (total_trechos - frequencia_documental + 0.5) / (frequencia_documental + 0.5));
        for (size_t i = 0; i < trechos_.size(); ++i) {
            const TrechoIndexado& trecho = trechos_[i];
            const uint32_t frequencia = frequencia_no_trecho(trecho, identificador);
            if (frequencia == 0) continue;
            const double tamanho_relativo =
                static_cast<double>(trecho.quantidade_termos) / tamanho_medio_;
            const double normalizacao = PESO_K1 * (1.0 - PESO_B + PESO_B * tamanho_relativo);
            pontuacoes[i] += idf * (static_cast<double>(frequencia) * (PESO_K1 + 1.0)) /
                             (static_cast<double>(frequencia) + normalizacao);
        }
    }
    for (size_t i = 0; i < trechos_.size(); ++i) {
        if (pontuacoes[i] > 0.0) resultados.push_back({&trechos_[i], pontuacoes[i]});
    }
    std::sort(resultados.begin(), resultados.end(),
              [](const ResultadoBusca& a, const ResultadoBusca& b) {
                  if (a.pontuacao != b.pontuacao) return a.pontuacao > b.pontuacao;
                  return a.trecho < b.trecho;
              });
    if (resultados.size() > limite) resultados.resize(limite);
    return resultados;
}
