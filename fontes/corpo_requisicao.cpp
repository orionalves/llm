#include "corpo_requisicao.hpp"
#include "json_escapar.hpp"

std::string montar_corpo_requisicao(const Configuracao& configuracao,
                                    const std::vector<Mensagem>& mensagens) {
    std::string corpo;
    corpo.reserve(256 + mensagens.size() * 128);
    corpo += "{\"model\":";
    adicionar_texto_json(corpo, configuracao.modelo);
    corpo += ",\"messages\":[";
    for (size_t i = 0; i < mensagens.size(); ++i) {
        if (i > 0) corpo.push_back(',');
        corpo += "{\"role\":";
        adicionar_texto_json(corpo, mensagens[i].papel);
        corpo += ",\"content\":";
        adicionar_texto_json(corpo, mensagens[i].conteudo);
        corpo.push_back('}');
    }
    corpo += "],\"temperature\":";
    corpo += std::to_string(configuracao.temperatura);
    if (configuracao.maximo_tokens > 0) {
        corpo += ",\"max_tokens\":";
        corpo += std::to_string(configuracao.maximo_tokens);
    }
    corpo += ",\"stream\":true}";
    return corpo;
}
