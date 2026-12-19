#pragma once

#include <utility>
#include <windows.h>
#include <winhttp.h>

class AlcaWinHttp {
public:
    explicit AlcaWinHttp(HINTERNET alca = nullptr) : alca_(alca) {}
    ~AlcaWinHttp() { if (alca_) WinHttpCloseHandle(alca_); }

    AlcaWinHttp(const AlcaWinHttp&) = delete;
    AlcaWinHttp& operator=(const AlcaWinHttp&) = delete;

    AlcaWinHttp(AlcaWinHttp&& outra) noexcept : alca_(std::exchange(outra.alca_, nullptr)) {}

    AlcaWinHttp& operator=(AlcaWinHttp&& outra) noexcept {
        if (this != &outra) {
            if (alca_) WinHttpCloseHandle(alca_);
            alca_ = std::exchange(outra.alca_, nullptr);
        }
        return *this;
    }

    HINTERNET get() const { return alca_; }
    explicit operator bool() const { return alca_ != nullptr; }

private:
    HINTERNET alca_ = nullptr;
};
