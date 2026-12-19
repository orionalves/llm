#pragma once

#include <condition_variable>
#include <mutex>
#include <thread>

class IndicadorPensando {
public:
    explicit IndicadorPensando(bool habilitado = true, int intervalo_milissegundos = 90);
    ~IndicadorPensando();
    IndicadorPensando(const IndicadorPensando&) = delete;
    IndicadorPensando& operator=(const IndicadorPensando&) = delete;

    void parar();

private:
    std::thread fluxo_;
    std::mutex trava_;
    std::condition_variable condicao_;
    bool parado_ = false;
    bool visivel_ = false;

    void animar(int intervalo_milissegundos);
    void apagar();
};
