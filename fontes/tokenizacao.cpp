#include "tokenizacao.hpp"
#include <string_view>
#include <unordered_set>

namespace {

bool e_caractere_de_token(unsigned char caractere) {
    if (caractere >= 0x80) return true;
    return (caractere >= 'a' && caractere <= 'z') || (caractere >= '0' && caractere <= '9');
}

bool e_palavra_vazia(const std::string& token) {
    static const std::unordered_set<std::string_view> PALAVRAS_VAZIAS = {
        "a", "o", "e", "de", "da", "do", "das", "dos", "em", "no", "na", "nos", "nas",
        "um", "uma", "uns", "umas", "para", "por", "com", "sem", "que", "se", "ao",
        "aos", "as", "os", "como", "mais", "mas", "ou", "ser", "sao", "são", "foi",
        "the", "of", "and", "to", "in", "is", "it", "for", "on", "with"};
    return PALAVRAS_VAZIAS.find(std::string_view(token)) != PALAVRAS_VAZIAS.end();
}

// Letras acentuadas maiúsculas do latim (U+00C0..U+00DE) ocupam 0xC3 0x80..0x9E em UTF-8.
bool minuscula_acentuada(unsigned char primeiro, unsigned char segundo, std::string& destino) {
    if (primeiro != 0xC3 || segundo < 0x80 || segundo > 0x9E || segundo == 0x97) return false;
    destino.push_back(static_cast<char>(0xC3));
    destino.push_back(static_cast<char>(segundo + 0x20));
    return true;
}

void finalizar_token(std::string& atual, std::vector<std::string>& tokens) {
    if (atual.size() >= 2 && !e_palavra_vazia(atual)) tokens.push_back(atual);
    atual.clear();
}

}  // namespace

void tokenizar_texto(const std::string& texto, std::vector<std::string>& tokens) {
    tokens.clear();
    std::string atual;
    const size_t tamanho = texto.size();
    for (size_t i = 0; i < tamanho; ++i) {
        unsigned char caractere = static_cast<unsigned char>(texto[i]);
        if (caractere >= 'A' && caractere <= 'Z') {
            caractere = static_cast<unsigned char>(caractere + ('a' - 'A'));
        }
        if (caractere == 0xC3 && i + 1 < tamanho &&
            minuscula_acentuada(caractere, static_cast<unsigned char>(texto[i + 1]), atual)) {
            ++i;
            continue;
        }
        if (e_caractere_de_token(caractere)) {
            atual.push_back(static_cast<char>(caractere));
            continue;
        }
        finalizar_token(atual, tokens);
    }
    finalizar_token(atual, tokens);
}
