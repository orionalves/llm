#include <winsock2.h>
#include <ws2tcpip.h>
#include "servidor_teste.hpp"
#include <stdexcept>
#include <utility>

namespace {

constexpr std::uintptr_t SOCKET_INVALIDO = static_cast<std::uintptr_t>(~0ull);

}  // namespace

ServidorTeste::ServidorTeste(RespostaSimulada resposta) : resposta_(std::move(resposta)) {
    WSADATA dados;
    if (WSAStartup(MAKEWORD(2, 2), &dados) != 0) {
        throw std::runtime_error("WSAStartup falhou");
    }
    const SOCKET escuta = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (escuta == INVALID_SOCKET) throw std::runtime_error("socket falhou");
    sockaddr_in endereco{};
    endereco.sin_family = AF_INET;
    endereco.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    endereco.sin_port = 0;
    if (bind(escuta, reinterpret_cast<sockaddr*>(&endereco), sizeof(endereco)) == SOCKET_ERROR ||
        listen(escuta, 1) == SOCKET_ERROR) {
        closesocket(escuta);
        throw std::runtime_error("não foi possível abrir o servidor de teste");
    }
    int tamanho = sizeof(endereco);
    getsockname(escuta, reinterpret_cast<sockaddr*>(&endereco), &tamanho);
    porta_ = ntohs(endereco.sin_port);
    escuta_ = static_cast<std::uintptr_t>(escuta);
    thread_ = std::thread([this] { atender(); });
}

ServidorTeste::~ServidorTeste() {
    if (escuta_ != SOCKET_INVALIDO) closesocket(static_cast<SOCKET>(escuta_));
    if (thread_.joinable()) thread_.join();
    WSACleanup();
}

std::string ServidorTeste::url_base() const {
    return "http://127.0.0.1:" + std::to_string(porta_) + "/v1";
}

std::string ServidorTeste::ultima_requisicao() {
    if (thread_.joinable()) thread_.join();
    return requisicao_recebida_;
}
