#include "json_analisador.hpp"
#include "json_escapar.hpp"
#include "testes.hpp"

TESTE(json_analisa_objeto_e_textos) {
    const std::string entrada =
        R"({"modelo":"gpt","n":2,"ok":true,"nulo":null,"lista":[1,2.5,"x"],)"
        R"("texto":"olá\nmundo \"ç\" \u00e3 \uD83D\uDE00"})";
    const ValorJson raiz = AnalisadorJson().analisar(entrada);
    VERIFICAR(raiz.tipo == ValorJson::Tipo::Objeto);
    VERIFICAR_TEXTO(raiz.membro("modelo")->texto_ou_vazio(), "gpt");
    VERIFICAR(raiz.membro("n")->numero == 2.0);
    VERIFICAR(raiz.membro("ok")->booleano);
    VERIFICAR(raiz.membro("nulo")->tipo == ValorJson::Tipo::Nulo);
    VERIFICAR_TEXTO(raiz.membro("lista")->indice(2)->texto_ou_vazio(), "x");
    VERIFICAR_TEXTO(raiz.membro("texto")->texto, "olá\nmundo \"ç\" ã 😀");
}

TESTE(json_rejeita_entrada_invalida) {
    bool lancou = false;
    try {
        AnalisadorJson().analisar("{\"a\": }");
    } catch (const ErroJson&) {
        lancou = true;
    }
    VERIFICAR(lancou);
    lancou = false;
    try {
        AnalisadorJson().analisar("{} extra");
    } catch (const ErroJson&) {
        lancou = true;
    }
    VERIFICAR(lancou);
}

TESTE(json_escapa_e_analisa_de_volta) {
    const std::string original = "linha 1\nlinha \"2\" \\ \t ç";
    const std::string json = escapar_texto_json(original);
    const ValorJson raiz = AnalisadorJson().analisar(json);
    VERIFICAR_TEXTO(raiz.texto_ou_vazio(), original);
    VERIFICAR_TEXTO(escapar_texto_json("a\tb"), "\"a\\tb\"");
}
