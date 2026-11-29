#include "HuffmanCoder.h"
#include <iostream>
#include <string>

using namespace std;

int main(int argc, char *argv[]) {
    if (argc != 4) {
        cerr << "Usage: ./zap [zap | unzap] inputFile outputFile" << endl;
        return EXIT_FAILURE;
    }

    string command = argv[1];
    string inputFile = argv[2];
    string outputFile = argv[3];

    HuffmanCoder coder;

    if (command == "zap") {
        coder.encoder(inputFile, outputFile);
    } else if (command == "unzap") {
        coder.decoder(inputFile, outputFile);
    } else {
        cerr << "Usage: ./zap [zap | unzap] inputFile outputFile" << endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
