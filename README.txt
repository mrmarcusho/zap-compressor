Project 3: zap
Marcus Ho

---

NOTE FOR REVIEWERS (added for my application; everything below this
note is the README I submitted with the assignment)

   Context:
   I completed this project individually for CS 15 (Data Structures) at
   Tufts University in Spring 2026, in about 15 hours. zap compresses a
   text file into a smaller file using Huffman coding, and unzap turns
   the compressed file back into the exact original text. The original
   assignment description belongs to the course staff, so it is not
   posted here; I am happy to provide it on request.

   What the course staff provided ("Starter code" folder):
   - HuffmanTreeNode.h and HuffmanTreeNode.o: the node class used to
     build the Huffman tree, plus a comparator for the priority queue.
     Staff gave us only the header and a pre-compiled .o file.
   - ZapUtil.h and ZapUtil.o: helper functions for reading and writing
     the compressed binary file, plus debugging helpers for printing and
     comparing trees. Again, only the header and a pre-compiled .o file.
   - A skeleton HuffmanCoder.h declaring the two required public
     functions, encoder() and decoder().
   - A Makefile template (its comments and "clean" rule are still in my
     Makefile), two small example programs, a sample corrupted file for
     testing, and a reference implementation that ran only on the
     course server.

   What I wrote ("My finished code" folder):
   - HuffmanCoder.cpp and the rest of HuffmanCoder.h: the whole
     compression and decompression algorithm: counting character
     frequencies, building the Huffman tree with a priority queue,
     generating each character's code, encoding the text, saving the
     tree in a compact form (serialization), rebuilding it
     (deserialization), decoding, and freeing the tree's memory.
   - phaseOne.h and phaseOne.cpp: the first checkpoint of the project
     (frequency counting and saving and rebuilding the tree), later moved into
     HuffmanCoder.
   - main.cpp, the build rules in the Makefile, unit_tests.h, and the
     test files Hello.txt, test.txt and test_mixed.txt.
   - This README.

   Why the code will not run on your computer:
   The program was written, compiled and tested on the Tufts CS
   department's Linux server. It depends on HuffmanTreeNode.o and
   ZapUtil.o, the pre-compiled files the course provided for that
   server, which are not included here. Without them, the program
   cannot be built, and it will not build or run as-is on Mac, Windows,
   or other Linux computers. The code is included for reading.
   Likewise, the unit tests and "the_zap" mentioned below rely on tools
   that exist only on the course server.

   Where to start reading:
   - HuffmanCoder.cpp: the heart of the project. Start with encoder(),
     which calls count_freqs(), build_tree() and generate_codes(), then
     read decoder() and deserialize_helper().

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