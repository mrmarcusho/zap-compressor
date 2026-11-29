#include "phaseOne.h"
#include <iostream>
#include <map>

using namespace std; 

/*
 * name:      count_freqs
 * purpose:   Count the frequency of each character in the given input stream
 *            and print each character with its frequency to cout.
 * parameters: text - an input stream to read characters from
 * effects:   Prints each character and its frequency to cout in the format
 *            "CHAR: NUM", one per line.
 */
void count_freqs(std::istream &text) {
    map<char, int> charCount; 

    char c; 
    while (text.get(c)) {
        charCount[c]++; 
    }
}

/*
 * name:      serialize_tree
 * purpose:   Serialize a Huffman tree into a string using preorder traversal.
 *            Internal nodes are represented as "I" and leaf nodes as "L"
 *            followed by the character stored in the leaf.
 * parameters: root - a pointer to the root of the Huffman tree to serialize
 * effects:   None.
 */
std::string serialize_tree(HuffmanTreeNode *root) {
    //base: if the node is a leaf, return "L" + character
    if (root->is_leaf()) {
        return string("L") + root->get_val();

    }
    //recursive case: return "I", seriealize left, serialize right 
    
    return "I" + serialize_tree(root->get_left()) 
               + serialize_tree(root->get_right()); 
}

/*
 * name:      helper
 * purpose:   Recursively deserialize a Huffman tree from a serialized string,
 *            using an index passed by reference to track the current position
 *            in the string.
 * parameters: s     - the serialized tree string
 *             index - reference to the current position in the string,
 *                     advanced as characters are consumed
 * effects:   Allocates HuffmanTreeNodes on the heap. Caller is responsible
 *            for freeing the returned tree.
 */
HuffmanTreeNode *helper(const string &s, int &index) {
    if (s[index] == 'L') {
        HuffmanTreeNode *node = new HuffmanTreeNode(s[index + 1]); 
        index += 2; 
        return node; 
    } else if (s[index] == 'I') {
        HuffmanTreeNode *node = new HuffmanTreeNode('\0'); 
        index++; 
        node->set_left(helper(s, index)); 
        node->set_right(helper(s, index)); 
        return node; 
    } 
}

/*
 * name:      deserialize_tree
 * purpose:   Reconstruct a Huffman tree from its serialized string
 *            representation.
 * parameters: s - a serialized tree string where "I" represents internal
 *                 nodes and "L" followed by a character represents leaves
 * effects:   Allocates HuffmanTreeNodes on the heap. Caller is responsible
 *            for freeing the returned tree.
 */
HuffmanTreeNode *deserialize_tree(const std::string &s) {
    int index = 0; 
    return helper(s, index); 
}  

