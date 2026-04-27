#ifndef BINARYSEARCHTREE_HPP
#define BINARYSEARCHTREE_HPP

#include "NodePool.hpp"

template <typename T>
class BinarySearchTree : public NodePool<T> {
  int* left_;
  int* right_;
  int root_;

  void PrintInOrder(int cur) const {
    if (cur == kNone) return;
    PrintInOrder(left_[cur]);
    std::cout << NodePool<T>::GetNodeValue(cur) << " ";
    PrintInOrder(right_[cur]);
  }

public:
  BinarySearchTree(int cap = kDefaultCap):
      NodePool<T>(cap),
      left_(new int[cap]),
      right_(new int[cap]),
      root_(kNone) {
    for (int i = 0; i < cap; ++i) left_[i] = kNone;
    for (int i = 0; i < cap; ++i) right_[i] = kNone;
    // std::cout << "BST constructor\n";
  }

  ~BinarySearchTree() {
    // std::cout << "BST destructor\n";
  }

  BinarySearchTree(const BinarySearchTree& other) {
    // std::cout << "BST copy constructor\n";
  }

  BinarySearchTree& operator=(const BinarySearchTree& other) {
    // std::cout << "BST copy assignment\n";
    return *this;
  }

  void Insert(T val) {
    int idx = NodePool<T>::CreateNode(val);
    left_[idx] = right_[idx] = kNone;

    if (root_ == kNone) {
      root_ = idx;
      return;
    }

    int current = root_;
    int parent = kNone;

    while (current != kNone) {
      parent = current;
      if (val < NodePool<T>::GetNodeValue(current)) {
        current = left_[current];
      } else {
        current = right_[current];
      }
    }

    if (val < NodePool<T>::GetNodeValue(parent)) {
      left_[parent] = idx;
    } else {
      right_[parent] = idx;
    }
  }

  void Print() const {
    std::cout << "BST in-order: ";
    PrintInOrder(root_);
    std::cout << "\n";
  }
};

#endif  // BINARYSEARCHTREE_HPP