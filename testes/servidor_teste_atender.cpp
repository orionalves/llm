#include <winsock2.h>
#include <ws2tcpip.h>
#include "servidor_teste.hpp"
#include <cstdio>
#include <cstdlib>

namespace {

std::string minusculas(std::string texto) {
    for (char& caractere : texto) {
        if (caractere >= 'A' && caractere <= 'Z') caractere = static_cast<char>(caractere + 32);
    }
    return texto;
}

size_t tamanho_do_corpo(const std::string& cabecalhos) {
    const std::string minusculo = minusculas(cabecalhos);
    const size_t posicao = minusculo.find("\ncontent-length:");
    if (posicao == std::string::npos) return 0;
    return static_cast<size_t>(std::strtoul(minusculo.c_str() + posicao + 16, nullptr, 10));
}

void enviar_tudo(SOCKET cliente, const std::string& dados) {
    size_t enviados = 0;
    while (enviados < dados.size()) {
        const int resultado = send(cliente, dados.data() + enviados,
                                   static_cast<int>(dados.size() - enviados), 0);
        if (resultado <= 0) return;
        enviados += static_cast<size_t>(resultado);
    }
}

std::string motivo_http(int status) {
    if (status == 200) return "OK";
    if (status == 400) return "Bad Request";
    if (status == 401) return "Unauthorized";
    if (status == 404) return "Not Found";
    if (status == 500) return "Internal Server Error";
    return "Status";
}

}  // namespace

void ServidorTeste::atender() {
    const SOCKET cliente = accept(static_cast<SOCKET>(escuta_), nullptr, nullptr);
    if (cliente == INVALID_SOCKET) return;
    std::string requisicao;
    char buffer[4096];
    size_t fim_cabecalho = std::string::npos;
    size_t tamanho_corpo = 0;
    for (;;) {
        const int recebidos = recv(cliente, buffer, sizeof(buffer), 0);
        if (recebidos <= 0) break;
        requisicao.append(buffer, static_cast<size_t>(recebidos));
        if (fim_cabecalho == std::string::npos) {
            fim_cabecalho = requisicao.find("\r\n\r\n");
            if (fim_cabecalho != std::string::npos) {
                tamanho_corpo = tamanho_do_corpo(requisicao.substr(0, fim_cabecalho));
            }
        }
        if (fim_cabecalho != std::string::npos &&
            requisicao.size() >= fim_cabecalho + 4 + tamanho_corpo) {
            break;
        }
    }
    requisicao_recebida_ = requisicao;
    const std::string cabecalhos =
        "HTTP/1.1 " + std::to_string(resposta_.status) + " " +
        motivo_http(resposta_.status) + "\r\nContent-Type: " + resposta_.tipo_conteudo +
        "\r\nTransfer-Encoding: chunked\r\nConnection: close\r\n\r\n";
    enviar_tudo(cliente, cabecalhos);
    for (const std::string& parte : resposta_.partes) {
        char tamanho_hex[32] = {};
        std::snprintf(tamanho_hex, sizeof(tamanho_hex), "%zx\r\n", parte.size());
        enviar_tudo(cliente, tamanho_hex);
        enviar_tudo(cliente, parte);
        enviar_tudo(cliente, "\r\n");
        if (resposta_.atraso_entre_partes_milissegundos > 0) {
            Sleep(resposta_.atraso_entre_partes_milissegundos);
        }
    }
    enviar_tudo(cliente, "0\r\n\r\n");
    closesocket(cliente);
}
