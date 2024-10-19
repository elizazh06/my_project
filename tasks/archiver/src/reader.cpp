#include "reader.h"

Reader::Reader(std::istream& is, Writer* writer) : Reader(is) {
    writer_ = writer;
}

Reader::Reader(std::istream& is) : buffer_(0), count_(8) {
    is_ = &is;
}

Reader Reader::operator=(Reader other) {
    is_ = other.is_;
    writer_ = other.writer_;
    buffer_ = other.buffer_;
    count_ = other.count_;
    return *this;
}

uint8_t Reader::Get() {
    return static_cast<uint8_t>(is_->get());
}

bool Reader::GetBit() {
    if (count_ == BYTE_SIZE) {
        count_ = 0;
        buffer_ = Get();
    }
    return (buffer_ >> count_++) & 1;
}

uint16_t Reader::ReadBlock() {
    uint16_t answer = 0;
    for (size_t i = 0; i < BLOCK_SIZE; ++i) {
        if (GetBit()) {
            answer += (1 << i);
        }
    }
    return answer;
}

std::vector<size_t> Reader::Count() {
    std::vector<size_t> count(NUMBER_OF_SYMBOLS, 0);
    while (is_->peek()) {
        count[Get()]++;
    }
    return count;
}

void Reader::ReadAndEncode(std::vector<Code>& codes) {
    std::vector<uint32_t> code_by_symbol(NUMBER_OF_SYMBOLS, 0);
    std::vector<size_t> lengths(NUMBER_OF_SYMBOLS, 0);
    for (auto code : codes) {
        code_by_symbol[code.symbol] = code.code;
        lengths[code.symbol] = code.length;
    }
    while (is_->peek()) {
        uint16_t symbol = Get();
        writer_->WriteSymbolCode(code_by_symbol[symbol], lengths[symbol]);
    }
}