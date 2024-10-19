#pragma once

#include "huffman.h"
#include "reader.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

struct TrieNode {
    uint16_t symbol;
    size_t count;
    TrieNode* go[2];

    TrieNode(size_t count, TrieNode* first, TrieNode* second, uint16_t symbol = 0);

    TrieNode();
    
    void WalkAroundTheTree(std::vector<size_t>& lengths, size_t depth);

    void AddCode(size_t depth, std::vector<Code>& codes, size_t& code_number);

    void Clear();
};

bool operator<(const TrieNode& x, const TrieNode& y);

class Trie {
private:
    TrieNode* root_;

public:
    Trie(TrieNode* root);

    void Build(std::vector<Code>& codes);

    ~Trie();

    uint16_t ReadSymbol(Reader& reader);

    std::vector<size_t> GetLengths();
};