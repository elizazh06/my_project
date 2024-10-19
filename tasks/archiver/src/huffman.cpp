#include "huffman.h"

Code::Code(size_t length, uint16_t symbol, uint32_t code) : code(code), length(length), symbol(symbol) {
}

std::vector<Code> CanonicalHuffman(std::vector<uint16_t>& symbols, std::vector<size_t>& lengths) {
    uint32_t current_code = 0;
    std::vector<Code> codes;
    for (size_t i = 0; i < symbols.size(); ++i) {
        codes.emplace_back(lengths[i], symbols[i], current_code);
        size_t bit = lengths[i] - 1;
        while ((current_code >> bit) & 1) {
            current_code -= (1 << bit);
            if (bit == 0) {
                break;
            }
            --bit;
        }
        current_code += (1 << bit);
    }
    return codes;
}