/*
 *  HuffmanCoder.h
 *  Marcus Ho
 *  mar 31 2026
 *
 *  CS 15 zap
 *
 *  Interface for the HuffmanCoder class, which provides public
 *  encoder and decoder methods for compressing and decompressing
 *  text files using Huffman coding.
 */

#ifndef _HUFFMAN_CODER
#define _HUFFMAN_CODER

#include <string>
#include <fstream>
#include <map>
#include "HuffmanTreeNode.h"

class HuffmanCoder {
    // Feel free to add additional private helper functions as well as a
    // constructor and destructor if necessary
   public:
        void encoder(const std::string &inputFile,
                     const std::string &outputFile);
        void decoder(const std::string &inputFile,
                     const std::string &outputFile);
    private:
        void count_freqs(std::istream &text, std::map<char, int> &freq);
        HuffmanTreeNode *build_tree(std::map<char, int> &freqs);
        void generate_codes(HuffmanTreeNode *node, std::string code,
                      std::map<char, std::string> &codes);
        std::string serialize_tree(HuffmanTreeNode *root);
        std::string decode_text(HuffmanTreeNode *root,
                                const std::string &encoded);
        HuffmanTreeNode *deserialize_tree(const std::string &s);
        HuffmanTreeNode *deserialize_helper(const std::string &s, int &index);
        void delete_tree(HuffmanTreeNode *node);
};

#endif