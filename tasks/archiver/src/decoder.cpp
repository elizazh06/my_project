#include "decoder.h"

Decoder::Decoder(char* filename) : filestream_(filename), reader_(filestream_) {
}

void Decoder::Decode() {
    bool one_more_file = true;
    while (one_more_file) {
        size_t symbols_count = reader_.ReadBlock();
        std::vector<uint16_t> symbols;
        for (size_t i = 0; i < symbols_count; ++i) {
            symbols[i] = reader_.ReadBlock();
        }
        std::vector<size_t> lengths;
        for (size_t i = 0; i < symbols_count; ++i) {
            lengths[i] = reader_.ReadBlock();
        }
        std::vector<Code> codes;
        for (size_t i = 0; i < symbols.size(); ++i) {
            codes.emplace_back(lengths[i], symbols[i]);
        }
        Trie trie(new TrieNode());
        trie.Build(codes);
        std::string filename;
        while (uint16_t x = trie.ReadSymbol(reader_) != FILENAME_END) {
            filename.push_back(static_cast<char>(x));
        }
        std::ofstream output(filename);
        while (uint16_t x = trie.ReadSymbol(reader_) != ARCHIVE_END && x != ONE_MORE_FILE) {
            output << static_cast<char>(x);
        }
    }
}