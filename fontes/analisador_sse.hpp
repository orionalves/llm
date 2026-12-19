#pragma once

#include <cstddef>
#include <functional>
#include <string>
#include <string_view>

class AnalisadorSse {
public:
    using AoReceberEvento = std::function<void(std::string_view)>;

    explicit AnalisadorSse(AoReceberEvento ao_receber_evento);

    void consumir(const char* dados, size_t tamanho);
    void finalizar();

private:
    std::string acumulado_;
    std::string dados_evento_;
    AoReceberEvento ao_receber_evento_;

    void processar_linha(const std::string& linha);
    void emitir_evento();
};
