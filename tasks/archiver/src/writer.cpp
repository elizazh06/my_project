#include "writer.h"

Writer::Writer(std::ostream& os) : os_(os), buffer_(0), count_(0) {
}

Writer::~Writer() {
}

void Writer::Print(bool bit) {
    if (bit) {
        buffer_ += (1 << count_);
    }
    count_++;
    if (count_ == BYTE_SIZE) {
        os_ << buffer_;
        buffer_ = 0;
        count_ = 0;
    }
}

void Writer::PrintBlock(size_t number) {
    for (size_t i = 0; i < BLOCK_SIZE; ++i) {
        Print(static_cast<bool>((number >> i) & 1));
    }
}

void Writer::WriteCodes(std::vector<Code>& codes) {
    PrintBlock(codes.size());
    std::vector<size_t> count(1, 0);
    for (auto code : codes) {
        PrintBlock(code.symbol);
        if (code.length == count.size()) {
            count.push_back(0);
        }
        ++count.back();
    }
    for (size_t i = 1; i < count.size(); ++i) {
        PrintBlock(count[i]);
    }
}

void Writer::WriteSymbolCode(uint32_t code, size_t length) {
    for (size_t i = 0; i < length; ++i) {
        Print(static_cast<bool>((code >> i) & 1));
    }
}