/*
 *  HuffmanCoder.cpp
 *  Marcus Ho
 *  mar 31 2026
 *
 *  CS 15 zap
 *
 *  Implementation of the HuffmanCoder class, which compresses and
 *  decompresses text files using Huffman coding. Provides encoder
 *  and decoder methods that build Huffman trees, generate binary
 *  codes, and serialize/deserialize trees for file storage.
 */

#include "HuffmanCoder.h"
#include "HuffmanTreeNode.h"
#include "ZapUtil.h"
#include <string>
#include <iostream>
#include <map>
#include <fstream>
#include <queue>

using namespace std;

/*
 * name: encoder
 * purpose: Compresses a text file using Huffman coding and writes the
 *          result to an output file
 * arguments: input_file - the file to compress
 *            output_file - the file to write compressed data to
 * returns: none
 * effects: Reads input file, builds Huffman tree, encodes text, and
 *          writes compressed output using writeZapFile
 */
void HuffmanCoder::encoder(const string &input_file,
                           const string &output_file) {
    map<char, int> charCount;
    ifstream in(input_file);
    if (not in.is_open()) {
        throw runtime_error("Unable to open file " + input_file);
    }

    char c;
    if (not in.get(c)) {
        cout << input_file << " is empty and cannot be compressed." << endl;
        return;
    }

    //make sure that count_freqs reads from beginning
    in.seekg(0);

    count_freqs(in, charCount);
    HuffmanTreeNode *root = build_tree(charCount);
    map<char, string> codes;
    generate_codes(root, "", codes);

    // re-read file to encode text
    in.clear();
    in.seekg(0);
    string encoded = "";
    char ch;
    while (in.get(ch)) {
        encoded += codes[ch];
    }

    // serialize tree and save
    string serialized = serialize_tree(root);
    writeZapFile(output_file, serialized, encoded);
    cout << "Success! Encoded given text using " << encoded.size()
         << " bits." << endl;

    // free memory
    delete_tree(root);
}

/*
 * name: count_freqs
 * purpose: Counts the frequency of each character in the input stream
 * arguments: text - the input stream to read characters from
 *            freq - map to store each character and its frequency
 * returns: none
 * effects: Populates freq map with character counts from the stream
 */
void HuffmanCoder::count_freqs(istream &text, map<char, int> &freq) {
    char c;
    while (text.get(c)) {
        freq[c]++;
    }
}

/*
 * name: build_tree
 * purpose: Builds a Huffman tree from a map of character frequencies
 * arguments: freqs - map of characters to their frequencies
 * returns: pointer to the root of the Huffman tree
 * effects: Allocates HuffmanTreeNodes on the heap
 */
HuffmanTreeNode *HuffmanCoder::build_tree(map<char, int> &freqs) {
    priority_queue<HuffmanTreeNode *, vector<HuffmanTreeNode *>,
                    NodeComparator> my_pq;

    for (auto keyValue : freqs) {
        my_pq.push(new HuffmanTreeNode(keyValue.first, keyValue.second));
    }

    while (my_pq.size() > 1) {
        HuffmanTreeNode *left = my_pq.top();
        my_pq.pop();
        HuffmanTreeNode *right = my_pq.top();
        my_pq.pop();

        HuffmanTreeNode *parent = new HuffmanTreeNode('\0', left->get_freq() +
                                                right->get_freq(), left, right);
        my_pq.push(parent);
    }

    return my_pq.top();
}

/*
 * name: generate_codes
 * purpose: Recursively generates Huffman codes for each character by
 *          traversing the tree (left = 0, right = 1)
 * arguments: node - current node in the Huffman tree
 *            code - the code built so far along the path
 *            codes - map to store each character and its binary code
 * returns: none
 * effects: Populates codes map with binary string codes for each leaf
 */
void HuffmanCoder::generate_codes(HuffmanTreeNode *node, string code,
                                  map<char, string> &codes) {
    if (node->is_leaf()) {
        if (code.empty()) {
            code = "0";
        }
        codes[node->get_val()] = code;
        return;
    }

    generate_codes(node->get_left(), code + "0", codes);
    generate_codes(node->get_right(), code + "1", codes);
}

/*
 * name: serialize_tree
 * purpose: Serializes a Huffman tree into a string using preorder
 *          traversal, with "I" for internal nodes and "L" + char
 *          for leaf nodes
 * arguments: root - pointer to the root of the Huffman tree
 * returns: the serialized string representation of the tree
 * effects: none
 */
std::string HuffmanCoder::serialize_tree(HuffmanTreeNode *root) {
    if (root->is_leaf()) {
        return string("L") + root->get_val();
    }

    return "I" + serialize_tree(root->get_left())
               + serialize_tree(root->get_right());
}

/*
 * name: decoder
 * purpose: Decompresses a zapped file and writes the original text
 *          to an output file
 * arguments: input_file - the zapped file to decompress
 *            output_file - the file to write decoded text to
 * returns: none
 * effects: Reads compressed file, rebuilds Huffman tree, decodes
 *          the binary string, and writes result to output file
 */
void HuffmanCoder::decoder(const string &input_file, 
                           const string &output_file) {
    // read the zap file to get the serialized tree and encoded bits
    pair<string, string> data = readZapFile(input_file);
    HuffmanTreeNode *root = deserialize_tree(data.first);
    string decoded = decode_text(root, data.second);

    // write the decoded text to the output file
    ofstream out(output_file);
    if (not out.is_open()) {
        delete_tree(root);
        throw runtime_error("Unable to open file " + output_file);
    }
    out << decoded;
    out.close();
    delete_tree(root);
}

/*
 * name: decode_text
 * purpose: Decodes a binary string back into text by traversing the
 *          Huffman tree
 * arguments: root - pointer to the root of the Huffman tree
 *            encoded - the binary string of 0s and 1s to decode
 * returns: the decoded plaintext string
 * effects: Throws runtime_error if encoding doesn't match the tree
 */
string HuffmanCoder::decode_text(HuffmanTreeNode *root, const string &encoded) {
    string decoded = "";
    //single character tree, each bit represents one copy of that char
    if (root->is_leaf()) {
        for (size_t i = 0; i < encoded.size(); i++) {
            decoded += root->get_val();
        }
        return decoded;
    }
    // walk down the tree using each bit
    HuffmanTreeNode *curr = root;
    for (size_t i = 0; i < encoded.size(); i++) {
        if (encoded[i] == '0') {
            curr = curr->get_left();
        } else {
            curr = curr->get_right();
        }
        //if found a character 
        if (curr->is_leaf()) {
            decoded += curr->get_val();
            curr = root;
        }
    }
    // if we ended in the middle of the tree
    if (curr != root) {
        delete_tree(root);
        throw runtime_error("Encoding did not match Huffman tree.");
    }
    return decoded;
}

/*
 * name: deserialize_tree
 * purpose: Reconstructs a Huffman tree from its serialized string
 * arguments: s - the serialized tree string
 * returns: pointer to the root of the reconstructed tree
 * effects: Allocates HuffmanTreeNodes on the heap
 */
HuffmanTreeNode *HuffmanCoder::deserialize_tree(const string &s) {
    int index = 0;
    return deserialize_helper(s, index);
}

/*
 * name: deserialize_helper
 * purpose: Recursively rebuilds the Huffman tree from a serialized
 *          string using an index to track position
 * arguments: s - the serialized tree string
 *            index - reference to current position in the string
 * returns: pointer to the root of the reconstructed subtree
 * effects: Allocates HuffmanTreeNodes on the heap, advances index
 */
HuffmanTreeNode *HuffmanCoder::deserialize_helper(const string &s, int &index) {
    if (s[index] == 'L') {
        HuffmanTreeNode *node = new HuffmanTreeNode(s[index + 1]);
        index += 2;
        return node;
    } else {
        HuffmanTreeNode *node = new HuffmanTreeNode('\0');
        index++;
        node->set_left(deserialize_helper(s, index));
        node->set_right(deserialize_helper(s, index));
        return node;
    }
}

/*
 * name: delete_tree
 * purpose: Recursively frees all memory allocated for the Huffman tree
 * arguments: node - pointer to the current node to delete
 * returns: none
 * effects: Deallocates all nodes in the tree rooted at node
 */
void HuffmanCoder::delete_tree(HuffmanTreeNode *node) {
    if (node == nullptr) return;
    delete_tree(node->get_left());
    delete_tree(node->get_right());
    delete node;
}
