#include "arquivo_util.hpp"
#include "corpo_requisicao.hpp"
#include "indice_documentos.hpp"
#include "json_analisador.hpp"
#include "recuperacao.hpp"
#include "segmentacao.hpp"
#include "testes.hpp"
#include <filesystem>
#include <fstream>

namespace {

std::string caminho_utf8(const std::filesystem::path& caminho) {
    return texto_de_caminho_utf8(caminho);
}

std::filesystem::path preparar_diretorio_de_documentos() {
    const std::filesystem::path diretorio =
        std::filesystem::temp_directory_path() / "prototipo_ia_testes_documentos";
    std::error_code erro;
    std::filesystem::remove_all(diretorio, erro);
    std::filesystem::create_directories(diretorio / "manuais", erro);
    std::ofstream(diretorio / "manuais" / "instalacao.md")
        << "# Instalação\n\nPara instalar o PrototipoIA, compile com CMake e MSVC. "
           "O executável fica em build/Release.\n";
    std::ofstream(diretorio / "manuais" / "configuracao.txt")
        << "A chave da API pode ser definida na variável de ambiente IA_CHAVE_API. "
           "O modelo padrão fica em configuracao.ini.\n";
    return diretorio;
}

}  // namespace

TESTE(recuperacao_encontra_trecho_relevante) {
    const std::filesystem::path diretorio = preparar_diretorio_de_documentos();
    IndiceDocumentos indice;
    indice.indexar_diretorio(caminho_utf8(diretorio), 1200);
    VERIFICAR(indice.quantidade_documentos() == 2);
    VERIFICAR(indice.quantidade_trechos() >= 2);
    const auto resultados = indice.buscar("Como definir a chave da API?", 4);
    VERIFICAR(!resultados.empty());
    VERIFICAR(resultados[0].trecho->texto.find("IA_CHAVE_API") != std::string::npos);
    VERIFICAR(indice.buscar("xilofone quântico", 4).empty());
    Configuracao configuracao;
    configuracao.instrucao_sistema = "Instrução base.";
    const auto mensagens =
        montar_mensagens_para_llm(configuracao, indice, {}, "Onde fica o executável?");
    VERIFICAR(mensagens.size() == 2);
    VERIFICAR(mensagens[0].papel == "system");
    VERIFICAR(mensagens[0].conteudo.find("Instrução base.") != std::string::npos);
    VERIFICAR(mensagens[0].conteudo.find("instalacao.md") != std::string::npos);
    VERIFICAR(mensagens[1].papel == "user");
    VERIFICAR_TEXTO(mensagens[1].conteudo, "Onde fica o executável?");
    const auto sem_contexto =
        montar_mensagens_para_llm(configuracao, indice, {}, "xilofone quântico");
    VERIFICAR_TEXTO(sem_contexto[0].conteudo, "Instrução base.");
}

TESTE(recuperacao_monta_corpo_json_com_contexto) {
    const std::filesystem::path diretorio = preparar_diretorio_de_documentos();
    IndiceDocumentos indice;
    indice.indexar_diretorio(caminho_utf8(diretorio), 1200);
    Configuracao configuracao;
    configuracao.modelo = "modelo-teste";
    const auto mensagens =
        montar_mensagens_para_llm(configuracao, indice, {}, "Onde fica o executável?");
    const std::string corpo = montar_corpo_requisicao(configuracao, mensagens);
    const ValorJson raiz = AnalisadorJson().analisar(corpo);
    const ValorJson* lista = raiz.membro("messages");
    VERIFICAR(lista && lista->lista.size() == 2);
    const std::string conteudo_sistema = lista->indice(0)->membro("content")->texto_ou_vazio();
    VERIFICAR(conteudo_sistema.find("instalacao.md") != std::string::npos);
    VERIFICAR_TEXTO(raiz.membro("model")->texto_ou_vazio(), "modelo-teste");
    VERIFICAR(raiz.membro("stream")->booleano);
    std::filesystem::remove_all(diretorio);
}

TESTE(segmentacao_respeita_tamanho_maximo) {
    std::string texto;
    for (int i = 0; i < 12; ++i) {
        texto += "Parágrafo número " + std::to_string(i) +
                 " com informação relevante sobre configuração.\n\n";
    }
    const auto trechos = dividir_em_trechos(texto, 200);
    VERIFICAR(trechos.size() >= 2);
    for (const std::string& trecho : trechos) VERIFICAR(trecho.size() <= 200);
    VERIFICAR(dividir_em_trechos("   \n\n  ", 200).empty());
}
