#include "recuperacao.hpp"

std::string montar_instrucao_sistema(const Configuracao& configuracao,
                                     const std::vector<ResultadoBusca>& resultados) {
    if (resultados.empty()) return configuracao.instrucao_sistema;
    std::string instrucao = configuracao.instrucao_sistema;
    instrucao += "\n\nTrechos recuperados da base de conhecimento. Use-os para responder "
                 "quando forem relevantes e cite a fonte no formato [número]. "
                 "Se os trechos não contiverem a resposta, diga isso claramente.\n";
    for (size_t i = 0; i < resultados.size(); ++i) {
        instrucao += "\n[" + std::to_string(i + 1) + "] Fonte: " + resultados[i].trecho->origem;
        instrucao += "\n" + resultados[i].trecho->texto + "\n";
    }
    return instrucao;
}

std::vector<Mensagem> montar_mensagens_para_llm(const Configuracao& configuracao,
                                                const IndiceDocumentos& indice,
                                                const std::vector<Mensagem>& historico,
                                                const std::string& pergunta) {
    std::vector<ResultadoBusca> resultados;
    if (configuracao.trechos_recuperados > 0 && indice.quantidade_trechos() > 0) {
        const size_t limite = static_cast<size_t>(configuracao.trechos_recuperados);
        resultados = indice.buscar(pergunta, limite);
    }
    std::vector<Mensagem> mensagens;
    mensagens.reserve(historico.size() + 2);
    mensagens.push_back({"system", montar_instrucao_sistema(configuracao, resultados)});
    mensagens.insert(mensagens.end(), historico.begin(), historico.end());
    mensagens.push_back({"user", pergunta});
    return mensagens;
}
