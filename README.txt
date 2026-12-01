Project 3: zap
Marcus Ho

---

Purpose

This program compresses and decompresses ASCII text files using Huffman coding.
The zap command takes a text file and produces a compressed version, and unzap
reverses the process to recover the original text.



Acknowledgements

None. 


Files

main.cpp
    Handles command line arguments and calls the encoder or decoder. Makes sure
    that the user passed the right number of arguments and a valid command.

HuffmanCoder.h
    Header file for the HuffmanCoder class. Declares the public encoder and
    decoder methods along with private helpers.

HuffmanCoder.cpp
    Full implementation of Huffman compression and decompression. Contains
    functions for counting frequencies, building the Huffman tree, generating
    codes, encoding/decoding text, and serializing/deserializing the tree.

unit_tests.h
    Unit tests for both Phase One and Phase Two, covering serialization,
    deserialization, encoding/decoding, and edge cases.

Makefile
    Build rules for compiling the zap executable and running unit tests.

Hello.txt
    A small sample text file used for manual testing.

---

Compiling and Running

To compile:
    make

To compress a file:
    ./zap zap inputFile outputFile

To decompress a file:
    ./zap unzap inputFile outputFile

---

Data Structures and Algorithms

Binary Tree (Huffman Tree)
    Each leaf stores a character and internal nodes represent merged frequency
    groups. Going left from a node means 0 and going right means 1, so the
    path from the root to a leaf gives you that character's binary code. A
    binary tree works well here because every character ends up on its own
    leaf, so no code is accidentally a shorter version of another code.
    Two other uses: (1) a binary search tree where you store sorted data and
    can search by going left or right at each node, and (2) representing math
    expressions where the leaves are numbers and the internal nodes are
    operators like + or *.

Priority Queue (Min-Heap)
    I used a std::priority_queue to build the
    Huffman tree. It always gives you the node with the lowest frequency on
    top, so you can pop the two smallest, merge them, and push the result
    back. Two other uses: (1) finding the shortest path in a graph, where you
    always want to process the closest unvisited node next, and (2) a
    simulation where events are scheduled by time and you always want to
    handle the earliest event first.

Map (std::map)
    I used one map to store how many times each character appears and another
    to store each character's Huffman code string. Maps let you look things
    up by key in O(log n) time, which kept the code straightforward. Two
    other uses: (1) counting how often each word shows up in a document, and
    (2) storing student IDs mapped to their grades so you can look up any
    student quickly.

Huffman Encoding Algorithm
    The encoder counts character frequencies, builds the tree bottom-up with
    the priority queue, then traverses the tree to assign codes. It re-reads
    the input and replaces each character with its code. The tree is serialized
    with a preorder traversal so the decoder can reconstruct it later.

Tree Deserialization Algorithm
    Uses recursion with a shared index into the serialized string. 'L' means
    read the next character as a leaf, 'I' means recursively build left and
    right subtrees. The index advances as the string is consumed, so the whole
    thing runs in a single pass.

---

Testing

Phase One:
I tested count_freqs by passing in strings like "BaNana",
"aaaa", "hi hi\nhi", and an empty string,
then checking the printed output matched expected frequencies.

For serialize_tree, I tested on the Figure 1 tree from the spec, a single
leaf node, and a small two-leaf tree, asserting the output string matched
the expected preorder format.

For deserialize_tree, I tested the same cases in reverse.
I also test to make sure serializing a tree and then deserializing the
result should produce an equivalent tree.

Phase Two:
I tested the encoder and decoder through unit
tests. Each test writes a string to a file, encodes it,
decodes it, and asserts the result matches the original.

Encoder tests:
- Normal text ("hello world") to verify basic encoding
- Nonexistent file to verify the correct runtime_error
  is thrown with the right message
- Empty file to verify it prints the empty message and
  does not crash or produce a zap file

Decoder tests:
- bad_zap_file to verify the decoder throws
  "Encoding did not match Huffman tree." when the
  encoded bits end in the middle of a tree traversal

Round-trip edge cases:
- Single repeated character ("aaaa") to test the single
  leaf tree case where each bit maps to one character
- Single character file ("x") to test the smallest
  non-empty input
- Two distinct characters ("aabb") to test the simplest
  multi-character tree
- Whitespace and newlines ("hi hi\nhi") to make sure
  istream::get() captures non-printable characters
- Special characters ("!@#$%^&*()") to verify all ASCII
  values survive encoding and decoding
- Tabs ("col1\tcol2\tcol3\n") to verify tab characters
  are preserved

Diff testing:
I created test files (Hello.txt, test.txt, test_mixed.txt)
and ran ./zap zap followed by ./zap unzap, then used diff
to confirm the output matched the original exactly. I also
cross-tested by encoding with my implementation and
decoding with the_zap, and vice versa, to make sure my
compressed files are compatible with the reference.

---

Hours Spent

15 hours