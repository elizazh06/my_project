#pragma once

#include <fstream>

#include "reader.h"
#include "trie.h"

class Decoder {
private:
    std::ifstream filestream_;
    Reader reader_;

public:
    Decoder(char* filename);

    ~Decoder();

    void Decode();
};