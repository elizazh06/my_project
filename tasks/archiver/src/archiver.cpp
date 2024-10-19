#pragma once

#include "decoder.h"
#include "encoder.h"

#include <fstream>

int main(int argc, char** argv) {
    if (argv[1] == "-c") {
        std::ofstream os(argv[2]);
        Writer writer(os);
        for (int i = 3; i < argc; ++i) {
            Encoder encoder(argv[i], writer, i == argc - 1);
            encoder.Encode();
        }
    } else {
        Decoder decoder(argv[2]);
        decoder.Decode();
    }
    return 0;
}


//g++ archiver.cpp reader.cpp writer.cpp encoder.cpp trie.cpp -o archiver