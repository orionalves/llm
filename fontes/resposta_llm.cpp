#include "resposta_llm.hpp"
#include "json_analisador.hpp"

namespace {

std::string mensagem_do_erro(const ValorJson& raiz) {
    const ValorJson* erro = raiz.membro("error");
    if (!erro || erro->tipo == ValorJson::Tipo::Nulo) return {};
    if (erro->tipo == ValorJson::Tipo::Texto) return erro->texto;
    const ValorJson* mensagem = erro->membro("message");
    if (mensagem && mensagem->tipo == ValorJson::Tipo::Texto) return mensagem->texto;
    return "erro retornado pela API";
}

void verificar_erro(const ValorJson& raiz) {
    const std::string mensagem = mensagem_do_erro(raiz);
    if (!mensagem.empty()) throw ErroRespostaLlm(mensagem);
}

const ValorJson* primeiro_item(const ValorJson& raiz, const char* chave) {
    const ValorJson* lista = raiz.membro(chave);
    if (!lista || lista->tipo != ValorJson::Tipo::Lista) return nullptr;
    return lista->indice(0);
}

std::string extrair_texto_do_campo(const ValorJson* escolha, const char* campo) {
    if (!escolha) return {};
    const ValorJson* objeto = escolha->membro(campo);
    if (!objeto) return {};
    const ValorJson* conteudo = objeto->membro("content");
    if (!conteudo || conteudo->tipo != ValorJson::Tipo::Texto) return {};
    return conteudo->texto;
}

ValorJson analisar_com_erro_claro(const std::string& json) {
    try {
        return AnalisadorJson().analisar(json);
    } catch (const ErroJson& erro) {
        throw ErroRespostaLlm(std::string("JSON inválido na resposta da API: ") + erro.what());
    }
}

}  // namespace

std::string extrair_conteudo_evento(std::string_view evento_json) {
    if (evento_json == "[DONE]" || evento_json.empty()) return {};
    const ValorJson raiz = analisar_com_erro_claro(std::string(evento_json));
    verificar_erro(raiz);
    const ValorJson* escolha = primeiro_item(raiz, "choices");
    std::string conteudo = extrair_texto_do_campo(escolha, "delta");
    if (conteudo.empty()) conteudo = extrair_texto_do_campo(escolha, "message");
    return conteudo;
}

std::string extrair_conteudo_resposta(const std::string& corpo_json) {
    const ValorJson raiz = analisar_com_erro_claro(corpo_json);
    verificar_erro(raiz);
    const std::string conteudo =
        extrair_texto_do_campo(primeiro_item(raiz, "choices"), "message");
    if (conteudo.empty()) throw ErroRespostaLlm("a API não retornou conteúdo");
    return conteudo;
}

std::string extrair_mensagem_erro(const std::string& corpo_json) {
    if (corpo_json.empty()) return "sem detalhes";
    try {
        const ValorJson raiz = analisar_com_erro_claro(corpo_json);
        const std::string mensagem = mensagem_do_erro(raiz);
        if (!mensagem.empty()) return mensagem;
        for (const char* chave : {"message", "detail", "erro"}) {
            const ValorJson* valor = raiz.membro(chave);
            if (valor && valor->tipo == ValorJson::Tipo::Texto) return valor->texto;
        }
    } catch (const std::exception&) {
    }
    std::string resumo = corpo_json.substr(0, 400);
    for (char& caractere : resumo) {
        if (caractere == '\n' || caractere == '\r' || caractere == '\t') caractere = ' ';
    }
    return resumo;
}
