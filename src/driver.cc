#include <iostream>

#include "BinarySearchTree.hpp"
#include "LinkedList.hpp"

const int kNineNine = 99, kLife = 42;

int main() {
  try {
    std::cout << "=== Constructing ===\n";
    LinkedList<int> ll;
    BinarySearchTree<int> bst;

    std::cout << "\n=== Inserting ===\n";
    for (int v : {5, 2, 8, 1, 9}) {
      ll.Insert(v);
      bst.Insert(v);
    }
    ll.Print();
    bst.Print();

    std::cout << "\n=== Copy constructor ===\n";
    LinkedList<int> ll2 = ll;
    BinarySearchTree<int> bst2 = bst;
    ll2.Insert(kNineNine);
    bst2.Insert(kNineNine);
    ll.Print();
    ll2.Print();
    bst.Print();
    bst2.Print();

    std::cout << "\n=== Copy assignment ===\n";
    LinkedList<int> ll3;
    ll3.Insert(kLife);
    ll3 = ll;
    ll3.Print();

    std::cout << "\n=== Destructing ===\n";
  } catch (std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
  }

  return 0;
}
