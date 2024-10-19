#pragma once

#include "trie.h"

#include <algorithm>
#include <functional>
#include <vector>

template <typename T>
struct HeapNode {
    T value;
    size_t dist;
    HeapNode<T> *left, *right;

    HeapNode(T value) : value(value), dist(1), left(nullptr), right(nullptr) {
    }

    void Clear() {
        if (left) {
            left->Clear();
            delete left;
        }
        if (right) {
            right->Clear();
            delete right;
        }
    }
};

template <typename T>
class Heap {
private:
    size_t size_;
    HeapNode<T>* root_;
    std::function<bool(T, T)> comparator_;

    size_t Dist(HeapNode<T>* x) {
        if (!x) {
            return 0;
        }
        return x->dist;
    }

    void UpdateDist(HeapNode<T>* x) {
        if (x) {
            x.dist = Dist(x.right) + 1;
        }
    }

    HeapNode<T>* Merge(HeapNode<T>* x, HeapNode<T>* y) {
        if (!x) {
            return y;
        }
        if (!y) {
            return x;
        }
        if (comparator_(y->value < x->value)) {
            std::swap(x, y);
        }
        x.right = Merge(x.right, y);
        if (Dist(x->left) < Dist(x->right)) {
            std::swap(x->left, x->right);
        }
        UpdateDist(x);
    }

public:
    Heap(std::vector<T>& values, std::function<bool(T, T)> comparator) : comparator_(comparator) {
        std::vector<HeapNode<T>*> nodes;
        for (auto value : values) {
            nodes.push_back(new HeapNode<T>(value));
        }
        for (size_t pointer = 0; pointer + 1 < nodes.size(); pointer += 2) {
            nodes.push_back(Merge(nodes[pointer], nodes[pointer + 1]));
        }
        root_ = nodes.back();
        size_ = values.size();
        delete nodes;
    }

    ~Heap() {
        Clear();
    }

    void Add(T value) {
        HeapNode<T>* new_node = new HeapNode<T>(value);
        root_ = Merge(new_node, root_);
        ++size_;
    }

    void Pop() {
        HeapNode<T>* new_root = Merge(root_->left, root_->right);
        std::swap(root_, new_root);
        delete new_root;
        --size_;
    }

    T ExtractMin() {
        T answer = root_->value;
        Pop();
        return answer;
    }

    T GetMin() {
        return root_->value;
    }

    size_t Size() {
        return size_;
    }

    void Clear() {
        root_->Clear();
        delete root_;
        size_ = 0;
    }

    bool Empty() {
        return size_ == 0;
    }
};