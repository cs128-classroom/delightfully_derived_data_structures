#ifndef LINKEDLIST_HPP
#define LINKEDLIST_HPP

#include "NodePool.hpp"

template <typename T>
class LinkedList : public NodePool<T> {
public:
  LinkedList(int cap = kDefaultCap):
      NodePool<T>(cap), next_(new int[cap]), head_(kNone) {
    for (int i = 0; i < cap; ++i) next_[i] = kNone;
    // std::cout << "LinkedList constructor\n";
  }

  ~LinkedList() {
    // std::cout << "LinkedList destructor\n";
  }

  LinkedList(const LinkedList& other) {
    // std::cout << "LinkedList copy constructor\n";
  }

  LinkedList& operator=(const LinkedList& other) {
    // std::cout << "LinkedList copy assignment\n";
    return *this;
  }

  void Insert(T val) {
    int idx = NodePool<T>::CreateNode(val);
    next_[idx] = kNone;

    if (head_ == kNone) {
      head_ = idx;
      return;
    }
    int cur = head_;
    while (next_[cur] != kNone) cur = next_[cur];
    next_[cur] = idx;
  }

  void Print() const {
    std::cout << "LinkedList: ";
    int cur = head_;
    while (cur != kNone) {
      std::cout << NodePool<T>::GetNodeValue(cur);
      if (next_[cur] != kNone) std::cout << " -> ";
      cur = next_[cur];
    }
    std::cout << (head_ == kNone ? "(empty)" : "") << "\n";
  }

private:
  int* next_;
  int head_;
};

#endif  // LINKEDLIST_HPP