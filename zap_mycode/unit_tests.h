/*
 *  unit_tests.h
 *  Marcus Ho
 *
 *  CS 15 Project 3: zap
 *
 *  Unit tests for Phase One and Phase Two functions.
 */

#include <cassert>
#include <sstream>
#include <string>
#include <fstream>
#include <stdexcept>

#include "phaseOne.h"
#include "ZapUtil.h"
#include "HuffmanCoder.h"

void test_count_freqs_banana() {
    std::istringstream ss("BaNana");
    count_freqs(ss);
    // Expected output: B: 1, N: 1, a: 3, n: 1
}

void test_count_freqs_single_char() {
    std::istringstream ss("aaaa");
    count_freqs(ss);
    // Expected output: a: 4
}

void test_count_freqs_with_whitespace() {
    std::istringstream ss("hi hi\nhi");
    count_freqs(ss);
    // Expected output: h: 3, i: 3, space: 1, newline: 1
}

void test_count_freqs_empty() {
    std::istringstream ss("");
    count_freqs(ss);
    // Expected output: nothing
}

void test_serialize_figure1() {
    HuffmanTreeNode *tree = makeFigure1Tree('\0');
    std::string result = serialize_tree(tree);
    assert(result == "IIILaLbILeLfILcLd");
}

void test_serialize_single_leaf() {
    HuffmanTreeNode *leaf = new HuffmanTreeNode('x', 5);
    std::string result = serialize_tree(leaf);
    assert(result == "Lx");
    delete leaf;
}

void test_serialize_small_tree() {
    HuffmanTreeNode *root = new HuffmanTreeNode('\0', 3);
    root->set_left(new HuffmanTreeNode('a', 1));
    root->set_right(new HuffmanTreeNode('b', 2));
    std::string result = serialize_tree(root);
    assert(result == "ILaLb");
    delete root->get_left();
    delete root->get_right();
    delete root;
}

// Helper to recursively free a tree
void delete_tree(HuffmanTreeNode *node) {
    if (node == nullptr) return;
    delete_tree(node->get_left());
    delete_tree(node->get_right());
    delete node;
}

void test_deserialize_single_leaf() {
    HuffmanTreeNode *tree = deserialize_tree("Lx");
    assert(tree->is_leaf());
    assert(tree->get_val() == 'x');
    delete tree;
}

void test_deserialize_small_tree() {
    HuffmanTreeNode *tree = deserialize_tree("ILaLb");
    assert(not tree->is_leaf());
    assert(tree->get_left()->is_leaf());
    assert(tree->get_left()->get_val() == 'a');
    assert(tree->get_right()->is_leaf());
    assert(tree->get_right()->get_val() == 'b');
    delete_tree(tree);
}

void test_deserialize_figure1() {
    HuffmanTreeNode *expected = makeFigure1Tree('\0');
    HuffmanTreeNode *result = deserialize_tree("IIILaLbILeLfILcLd");
    assert(treeEquals(expected, result, false, false));
    delete_tree(expected);
    delete_tree(result);
}

void test_deserialize_serialize_roundtrip() {
    HuffmanTreeNode *tree = makeFigure1Tree('\0');
    std::string serialized = serialize_tree(tree);
    HuffmanTreeNode *rebuilt = deserialize_tree(serialized);
    assert(treeEquals(tree, rebuilt, false, false));
    delete_tree(tree);
    delete_tree(rebuilt);
}

// helper to write a string to a temp file
void write_test_file(const std::string &path,
                     const std::string &contents) {
    std::ofstream out(path);
    out << contents;
    out.close();
}

// helper to read a file into a string
std::string read_test_file(const std::string &path) {
    std::ifstream in(path);
    std::string result = "";
    char c;
    while (in.get(c)) {
        result += c;
    }
    in.close();
    return result;
}

// test encoder/decoder round-trip on normal text
void test_roundtrip_normal() {
    std::string original = "hello world";
    write_test_file("test_normal.txt", original);

    HuffmanCoder coder;
    coder.encoder("test_normal.txt", "test_normal.zap");
    coder.decoder("test_normal.zap",
                  "test_normal_out.txt");

    std::string result =
        read_test_file("test_normal_out.txt");
    assert(result == original);
}

// test round-trip with single character repeated
void test_roundtrip_single_char() {
    std::string original = "aaaa";
    write_test_file("test_single.txt", original);

    HuffmanCoder coder;
    coder.encoder("test_single.txt", "test_single.zap");
    coder.decoder("test_single.zap",
                  "test_single_out.txt");

    std::string result =
        read_test_file("test_single_out.txt");
    assert(result == original);
}

// test empty file prints message and does not crash
void test_encoder_empty_file() {
    write_test_file("test_empty.txt", "");
    HuffmanCoder coder;
    coder.encoder("test_empty.txt", "test_empty.zap");
}

// test empty file does not create a zap file
void test_encoder_empty_no_output() {
    write_test_file("test_empty2.txt", "");
    HuffmanCoder coder;
    coder.encoder("test_empty2.txt", "test_empty2.zap");
    // should just print message, not crash
}

// test encoder throws on nonexistent file
void test_encoder_bad_file() {
    HuffmanCoder coder;
    bool threw = false;
    try {
        coder.encoder("nonexistent.txt", "out.zap");
    } catch (const std::runtime_error &e) {
        threw = true;
        std::string msg = e.what();
        assert(msg ==
            "Unable to open file nonexistent.txt");
    }
    assert(threw);
}

// test decoder throws on bad encoding
void test_decoder_bad_encoding() {
    HuffmanCoder coder;
    bool threw = false;
    try {
        coder.decoder("bad_zap_file", "bad_out.txt");
    } catch (const std::runtime_error &e) {
        threw = true;
        std::string msg = e.what();
        assert(msg ==
            "Encoding did not match Huffman tree.");
    }
    assert(threw);
}

// test round-trip with whitespace and newlines
void test_roundtrip_whitespace() {
    std::string original = "hi hi\nhi";
    write_test_file("test_ws.txt", original);

    HuffmanCoder coder;
    coder.encoder("test_ws.txt", "test_ws.zap");
    coder.decoder("test_ws.zap", "test_ws_out.txt");

    std::string result = read_test_file("test_ws_out.txt");
    assert(result == original);
}

// test round-trip with just one character in file
void test_roundtrip_one_char() {
    std::string original = "x";
    write_test_file("test_one.txt", original);

    HuffmanCoder coder;
    coder.encoder("test_one.txt", "test_one.zap");
    coder.decoder("test_one.zap", "test_one_out.txt");

    std::string result =
        read_test_file("test_one_out.txt");
    assert(result == original);
}

// test round-trip with two distinct characters
void test_roundtrip_two_chars() {
    std::string original = "aabb";
    write_test_file("test_two.txt", original);

    HuffmanCoder coder;
    coder.encoder("test_two.txt", "test_two.zap");
    coder.decoder("test_two.zap", "test_two_out.txt");

    std::string result =
        read_test_file("test_two_out.txt");
    assert(result == original);
}

// test round-trip preserves special characters
void test_roundtrip_special_chars() {
    std::string original = "!@#$%^&*()";
    write_test_file("test_spec.txt", original);

    HuffmanCoder coder;
    coder.encoder("test_spec.txt", "test_spec.zap");
    coder.decoder("test_spec.zap", "test_spec_out.txt");

    std::string result =
        read_test_file("test_spec_out.txt");
    assert(result == original);
}

// test round-trip preserves tabs
void test_roundtrip_tabs() {
    std::string original = "col1\tcol2\tcol3\n";
    write_test_file("test_tabs.txt", original);

    HuffmanCoder coder;
    coder.encoder("test_tabs.txt", "test_tabs.zap");
    coder.decoder("test_tabs.zap", "test_tabs_out.txt");

    std::string result =
        read_test_file("test_tabs_out.txt");
    assert(result == original);
}
