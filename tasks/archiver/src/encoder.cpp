#include "encoder.h"

void Encoder::UpdateReader() {
    finamestream_ = std::istringstream(std::string(filename_));
    filestream_ = std::ifstream(filename_);
    filenamereader_ = Reader(finamestream_, writer_);
    filereader_ = Reader(filestream_, writer_);
}

Encoder::Encoder(const char* filename, Writer& writer, bool is_last) :
is_last_(is_last),
filename_(filename) {
    writer_ = &writer;
    UpdateReader();
}

Encoder::~Encoder() {
}

bool Encoder::SymbolComparator(uint16_t x, uint16_t y) {
    return std::tie(lengths_[x], x) < std::tie(lengths_[y], y);
}

void Encoder::BuildTrie() {
    std::vector<TrieNode*> parts_of_trie;
    for (auto symbol : symbols_) {
        parts_of_trie.emplace_back(file_count_[symbol], nullptr, nullptr, symbol);
    }
    Heap<TrieNode*> heap(parts_of_trie, [](TrieNode* x, TrieNode* y) { return *x < *y; });
    while (heap.Size() > 1) {
        TrieNode* first = heap.ExtractMin();
        TrieNode* second = heap.ExtractMin();
        heap.Add(new TrieNode(first->count + second->count, first, second));
    }
    TrieNode* root = heap.ExtractMin();
    if (symbols_.size() == 1) {
        root = new TrieNode(root->count, root, nullptr);
    }
    Trie trie(root);
    lengths_ = trie.GetLengths();
}

void Encoder::Encode() {
    std::vector<size_t> filename_count = filenamereader_.Count();
    file_count_ = filereader_.Count();
    for (int i = 0; i < file_count_.size(); ++i) {
        file_count_[i] += filename_count[i];
        if (file_count_.size() - i <= 3) {
            ++file_count_[i];
        }
    }
    
    for (uint16_t i = 0; i < NUMBER_OF_SYMBOLS; ++i) {
        if (file_count_[i] > 0) {
            symbols_.push_back(i);
        }
    }

    BuildTrie();

    std::sort(symbols_.begin(), symbols_.end(), SymbolComparator);
    codes_ = CanonicalHuffman(symbols_, lengths_);

    writer_->WriteCodes(codes_);

    UpdateReader();
    filenamereader_.ReadAndEncode(codes_);


    int32_t filename_end = 0;
    int32_t archive_end = 0;
    int32_t one_more_file = 0;
    size_t filename_end_length = 0;
    size_t archive_end_length = 0;
    size_t one_more_file_length = 0;
    for (auto code : codes_) {
        if (code.symbol == FILENAME_END) {
            filename_end = code.code;
            filename_end_length = code.length;
        }
        if (code.symbol == ARCHIVE_END) {
            archive_end = code.code;
            archive_end_length = code.length;
        }
        if (code.symbol == ONE_MORE_FILE) {
            one_more_file = code.code;
            one_more_file_length = code.length;
        }
    }
    writer_->WriteSymbolCode(filename_end, filename_end_length);
    filereader_.ReadAndEncode(codes_);

    if (is_last_) {
        writer_->WriteSymbolCode(archive_end, archive_end_length);
    } else {
        writer_->WriteSymbolCode(one_more_file, one_more_file_length);
    }
}