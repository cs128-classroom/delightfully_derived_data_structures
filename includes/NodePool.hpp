#ifndef NODEPOOL_HPP
#define NODEPOOL_HPP

#include <iostream>
#include <stdexcept>

#include "Node.hpp"

constexpr int kNone = -1;
constexpr int kDefaultCap = 16;

template <typename T>
class NodePool {
  Node<T>** pool_;
  int poolSize_ = 0;
  int poolCap_;

public:
  NodePool(int cap = kDefaultCap): pool_(new Node<T>*[cap]), poolCap_(cap) {
    // std::cout << "NodePool constructor (cap=" << cap << ")\n";
  }

  ~NodePool() {
    // std::cout << "NodePool destructor\n";
    for (int i = 0; i < poolSize_; ++i) delete pool_[i];
    delete[] pool_;
  }

  NodePool(const NodePool& other):
      pool_(new Node<T>*[other.poolCap_]),
      poolSize_(other.poolSize_),
      poolCap_(other.poolCap_) {
    for (int i = 0; i < poolSize_; ++i)
      pool_[i] = new Node<T>(other.pool_[i]->val);
    // std::cout << "NodePool copy constructor\n";
  }

  NodePool& operator=(const NodePool& other) {
    // std::cout << "NodePool copy assignment\n";
    if (this == &other) return *this;

    auto** new_pool = new Node<T>*[other.poolCap_];
    for (int i = 0; i < other.poolSize_; ++i)
      new_pool[i] = new Node<T>(other.pool_[i]->val);

    for (int i = 0; i < poolSize_; ++i) delete pool_[i];
    delete[] pool_;

    pool_ = new_pool;
    poolSize_ = other.poolSize_;
    poolCap_ = other.poolCap_;
    return *this;
  }

  int CreateNode(T val) {
    if (poolSize_ == poolCap_) throw std::overflow_error("NodePool is full");
    int idx = poolSize_;
    pool_[poolSize_++] = new Node<T>(val);
    return idx;
  }

  T GetNodeValue(int idx) const {
    if (idx >= poolSize_) throw std::runtime_error("Invalid index");
    Node<T>* cur = pool_[idx];
    if (cur == nullptr) throw std::runtime_error("Node is null");
    return cur->val;
  }

  void PrintPool() const {
    // std::cout << "NodePool [";
    for (int i = 0; i < poolSize_; ++i)
      std::cout << (i > 0 ? ", " : "") << pool_[i]->val;
    std::cout << "]\n";
  }

  int GetSize() const { return poolSize_; }
  int GetCapacity() const { return poolCap_; }
};

#endif  // NODEPOOL_HPP