#include "trie.h"

TrieNode::TrieNode(size_t count, TrieNode* first, TrieNode* second, uint16_t symbol = 0) : count(count), symbol(symbol) {
    go[0] = first;
    go[1] = second;
}

void TrieNode::Clear() {
    if (go[0]) {
        go[0]->Clear();
        delete go[0];
    }
    if (go[1]) {
        go[1]->Clear();
        delete go[1];
    }
}

void TrieNode::WalkAroundTheTree(std::vector<size_t>& lengths, size_t depth) {
    if (go[0]) {
        go[0]->WalkAroundTheTree(lengths, depth + 1);
    }
    if (go[1]) {
        go[1]->WalkAroundTheTree(lengths, depth + 1);
    }
    if (!go[0] && !go[1]) {
        lengths.push_back(depth);
    }
}

void TrieNode::AddCode(size_t depth, std::vector<Code>& codes, size_t& code_number) {
    if (depth == codes[code_number].length) {
        symbol = codes[code_number].symbol;
        ++code_number;
        return;
    }
    go[0] = new TrieNode();
    go[0]->AddCode(depth + 1, codes, code_number);
    if (code_number == codes.size()) {
        return;
    }
    go[1] = new TrieNode();
    go[1]->AddCode(depth + 1, codes, code_number);
}

bool operator<(const TrieNode &x, const TrieNode &y) {
    return std::tie(x.count, x.symbol) < std::tie(y.count, y.symbol);
}

Trie::Trie(TrieNode* root) : root_(root) {
}

void Trie::Build(std::vector<Code>& codes) {
    size_t code_number = 0;
    root_->AddCode(0, codes, code_number);
}

Trie::~Trie() {
    root_->Clear();
    delete root_;
}

uint16_t Trie::ReadSymbol(Reader& reader) {
    TrieNode* current = root_;
    while (current->go[0] || current->go[1]) {
        if (reader.GetBit()) {
            current = current->go[1];
        } else {
            current = current->go[0];
        }
    }
    return current->symbol;
}

std::vector<size_t> Trie::GetLengths() {
    std::vector<size_t> lengths;
    root_->WalkAroundTheTree(lengths, 0);
    std::sort(lengths.begin(), lengths.end());
    return lengths;
}