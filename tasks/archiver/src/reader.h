#pragma once

#include "writer.h"

#include <istream>
#include <vector>
#include <cstdint>

constexpr size_t NUMBER_OF_SYMBOLS = 259;
constexpr size_t FILENAME_END = 256;
constexpr size_t ONE_MORE_FILE = 257;
constexpr size_t ARCHIVE_END = 258;

std::vector<uint32_t> CodeBySymbol(std::vector<Code>& codes, size_t number_of_symbols);

class Reader {
private:
    uint8_t buffer_;
    size_t count_;
    std::istream* is_;
    Writer* writer_;

    uint8_t Get();

public:
    Reader(std::istream& is, Writer* writer);

    Reader(std::istream& is);

    Reader();

    ~Reader();

    bool GetBit();
    
    uint16_t ReadBlock();

    std::vector<size_t> Count();

    void ReadAndEncode(std::vector<Code>& codes);

    Reader operator=(Reader rhs);
};