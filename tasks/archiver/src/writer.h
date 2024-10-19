#pragma once

#include "encoder.h"
#include "huffman.h"

#include <cstdint>
#include <ostream>
#include <vector>

constexpr size_t BLOCK_SIZE = 9;
constexpr size_t BYTE_SIZE = 8;

class Writer {
private:
    std::ostream& os_;
    uint8_t buffer_;
    size_t count_;

    void Print(bool bit);

    void PrintBlock(size_t number);

public:
    Writer(std::ostream& os);

    ~Writer();

    void WriteCodes(std::vector<Code>& codes);

    void WriteSymbolCode(uint32_t code, size_t length);
};