#pragma once

#include "heap.h"
#include "reader.h"
#include "trie.h"
#include "writer.h"

#include <algorithm>
#include <fstream>
#include <istream>
#include <sstream>
#include <vector>

class Encoder {
private:
    bool is_last_;
    const char* filename_;
    Reader filenamereader_;
    Reader filereader_;
    Writer* writer_;
    std::vector<Code> codes_;
    std::vector<uint16_t> symbols_;
    std::vector<size_t> lengths_;
    std::vector<size_t> file_count_;
    std::istringstream finamestream_;
    std::ifstream filestream_;

    bool SymbolComparator(uint16_t x, uint16_t y);

    void BuildTrie();

    void UpdateReader();

public:
    Encoder(const char* filename, Writer& writer, bool is_last);

    ~Encoder();

    void Encode();
};