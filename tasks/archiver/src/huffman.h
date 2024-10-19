#include <cstddef>
#include <cstdint>
#include <vector>

struct Code {
    uint32_t code;
    size_t length;
    uint16_t symbol;

    Code(size_t length, uint16_t symbol, uint32_t code);
};

std::vector<Code> CanonicalHuffman(std::vector<uint16_t>& symbols, std::vector<size_t>& lengths);