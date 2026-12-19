#pragma once

#include <string>
#include <vector>

struct ArquivoTexto {
    std::string origem;
    std::string conteudo;
};

std::vector<ArquivoTexto> carregar_arquivos_texto(const std::string& diretorio_utf8);
