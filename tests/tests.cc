// clang-format off
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//  Written By : <Your Name>                  Environment : ubuntu:bionic               //
//  Date ......: <00/00/00>                      Compiler ...: clang-10                    //
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
// clang-format on
/////////////////////////////////////////////////////////////////////////////////////////////
//                             Framework Set-up //
/////////////////////////////////////////////////////////////////////////////////////////////
#ifndef CATCH_CONFIG_MAIN
#  define CATCH_CONFIG_MAIN
#endif
#include "catch.hpp"
/////////////////////////////////////////////////////////////////////////////////////////////
//                                 Includes //
/////////////////////////////////////////////////////////////////////////////////////////////
#include <sstream>
#include <stdexcept>

#include "BinarySearchTree.hpp"
#include "LinkedList.hpp"

/////////////////////////////////////////////////////////////////////////////////////////////
//                             Helpers/Constants //
/////////////////////////////////////////////////////////////////////////////////////////////

const int kSevenSeven = 77, kNineNine = 99, kLife = 42;

std::string CaptureOutput(const std::function<void()>& func) {
  std::ostringstream oss;
  std::streambuf* old_cout = std::cout.rdbuf(oss.rdbuf());
  func();
  std::cout.rdbuf(old_cout);
  return oss.str();
}

/////////////////////////////////////////////////////////////////////////////////////////////
//                                Test Cases //
/////////////////////////////////////////////////////////////////////////////////////////////

TEST_CASE("LinkedList Copy Constructor", "[linkedlist_copy_constructor]") {
  LinkedList<int> ll;
  for (int v : {5, 2, 8}) ll.Insert(v);

  LinkedList<int> ll2 = ll;

  std::string original = CaptureOutput([&]() { ll.Print(); });
  std::string copy = CaptureOutput([&]() { ll2.Print(); });

  REQUIRE(original == copy);
}

TEST_CASE("LinkedList Copy Constructor Deep Copy", "[linkedlist_copy_deep]") {
  LinkedList<int> ll;
  for (int v : {5, 2, 8}) ll.Insert(v);

  LinkedList<int> ll2 = ll;
  ll2.Insert(kNineNine);

  std::string original = CaptureOutput([&]() { ll.Print(); });
  std::string copy = CaptureOutput([&]() { ll2.Print(); });

  REQUIRE(original != copy);
  REQUIRE(original.find("99") == std::string::npos);
  REQUIRE(copy.find("99") != std::string::npos);
}

TEST_CASE("LinkedList Copy Assignment", "[linkedlist_copy_assignment]") {
  LinkedList<int> ll;
  for (int v : {5, 2, 8}) ll.Insert(v);

  LinkedList<int> ll2;
  ll2.Insert(kLife);

  ll2 = ll;

  std::string original = CaptureOutput([&]() { ll.Print(); });
  std::string assigned = CaptureOutput([&]() { ll2.Print(); });

  REQUIRE(original == assigned);
  REQUIRE(assigned.find("42") == std::string::npos);
}

TEST_CASE("LinkedList Copy Assignment Deep Copy", "[linkedlist_assign_deep]") {
  LinkedList<int> ll;
  for (int v : {5, 2, 8}) ll.Insert(v);

  LinkedList<int> ll2;
  ll2.Insert(kLife);

  ll2 = ll;
  ll2.Insert(kSevenSeven);

  std::string original = CaptureOutput([&]() { ll.Print(); });
  std::string modified = CaptureOutput([&]() { ll2.Print(); });

  REQUIRE(original != modified);
  REQUIRE(original.find("77") == std::string::npos);
  REQUIRE(modified.find("77") != std::string::npos);
}

TEST_CASE("LinkedList Print", "[linkedlist_print]") {
  LinkedList<int> ll;
  for (int v : {3, 1, 4, 1, 5}) ll.Insert(v);

  std::string output = CaptureOutput([&]() { ll.Print(); });

  REQUIRE(output.find("LinkedList:") != std::string::npos);
  REQUIRE(output.find("3") != std::string::npos);
  REQUIRE(output.find("1") != std::string::npos);
  REQUIRE(output.find("4") != std::string::npos);
  REQUIRE(output.find("5") != std::string::npos);
  REQUIRE(output.find("->") != std::string::npos);
}

TEST_CASE("LinkedList Self Assignment", "[linkedlist_self_assign]") {
  LinkedList<int> ll;
  for (int v : {5, 2, 8}) ll.Insert(v);

  ll = ll;

  std::string output = CaptureOutput([&]() { ll.Print(); });
  REQUIRE(output.find("5") != std::string::npos);
  REQUIRE(output.find("2") != std::string::npos);
  REQUIRE(output.find("8") != std::string::npos);
}

TEST_CASE("BinarySearchTree Copy Constructor", "[bst_copy_constructor]") {
  BinarySearchTree<int> bst;
  for (int v : {5, 2, 8, 1, 9}) bst.Insert(v);

  BinarySearchTree<int> bst2 = bst;

  std::string original = CaptureOutput([&]() { bst.Print(); });
  std::string copy = CaptureOutput([&]() { bst2.Print(); });

  REQUIRE(original == copy);
}

TEST_CASE("BinarySearchTree Copy Constructor Deep Copy", "[bst_copy_deep]") {
  BinarySearchTree<int> bst;
  for (int v : {5, 2, 8, 1, 9}) bst.Insert(v);

  BinarySearchTree<int> bst2 = bst;
  bst2.Insert(kNineNine);

  std::string original = CaptureOutput([&]() { bst.Print(); });
  std::string copy = CaptureOutput([&]() { bst2.Print(); });

  REQUIRE(original != copy);
  REQUIRE(original.find("99") == std::string::npos);
  REQUIRE(copy.find("99") != std::string::npos);
}

TEST_CASE("BinarySearchTree Copy Assignment", "[bst_copy_assignment]") {
  BinarySearchTree<int> bst;
  for (int v : {5, 2, 8, 1, 9}) bst.Insert(v);

  BinarySearchTree<int> bst2;
  bst2.Insert(kLife);

  bst2 = bst;

  std::string original = CaptureOutput([&]() { bst.Print(); });
  std::string assigned = CaptureOutput([&]() { bst2.Print(); });

  REQUIRE(original == assigned);
  REQUIRE(assigned.find("42") == std::string::npos);
}

TEST_CASE("BinarySearchTree Copy Assignment Deep Copy", "[bst_assign_deep]") {
  BinarySearchTree<int> bst;
  for (int v : {5, 2, 8, 1, 9}) bst.Insert(v);

  BinarySearchTree<int> bst2;
  bst2.Insert(kLife);

  bst2 = bst;
  bst2.Insert(kSevenSeven);

  std::string original = CaptureOutput([&]() { bst.Print(); });
  std::string modified = CaptureOutput([&]() { bst2.Print(); });

  REQUIRE(original != modified);
  REQUIRE(original.find("77") == std::string::npos);
  REQUIRE(modified.find("77") != std::string::npos);
}

TEST_CASE("BinarySearchTree Print In Order", "[bst_print]") {
  BinarySearchTree<int> bst;
  for (int v : {5, 2, 8, 1, 9}) bst.Insert(v);

  std::string output = CaptureOutput([&]() { bst.Print(); });

  REQUIRE(output.find("BST in-order:") != std::string::npos);
  size_t pos1 = output.find("1");
  size_t pos2 = output.find("2");
  size_t pos5 = output.find("5");
  size_t pos8 = output.find("8");
  size_t pos9 = output.find("9");

  REQUIRE(pos1 < pos2);
  REQUIRE(pos2 < pos5);
  REQUIRE(pos5 < pos8);
  REQUIRE(pos8 < pos9);
}

TEST_CASE("BinarySearchTree Self Assignment", "[bst_self_assign]") {
  BinarySearchTree<int> bst;
  for (int v : {5, 2, 8, 1, 9}) bst.Insert(v);

  bst = bst;

  std::string output = CaptureOutput([&]() { bst.Print(); });
  REQUIRE(output.find("1") != std::string::npos);
  REQUIRE(output.find("2") != std::string::npos);
  REQUIRE(output.find("5") != std::string::npos);
  REQUIRE(output.find("8") != std::string::npos);
  REQUIRE(output.find("9") != std::string::npos);
}

TEST_CASE("LinkedList Empty Print", "[linkedlist_empty]") {
  LinkedList<int> ll;

  std::string output = CaptureOutput([&]() { ll.Print(); });

  REQUIRE(output.find("LinkedList:") != std::string::npos);
  REQUIRE(output.find("(empty)") != std::string::npos);
}

TEST_CASE("BinarySearchTree Single Element", "[bst_single]") {
  BinarySearchTree<int> bst;
  bst.Insert(kLife);

  std::string output = CaptureOutput([&]() { bst.Print(); });

  REQUIRE(output.find("42") != std::string::npos);
}

//////////////////////////////////////////////////////////////////////////////////////////////