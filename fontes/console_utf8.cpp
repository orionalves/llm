#include "console_utf8.hpp"
#include <windows.h>

void configurar_console_utf8() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}
