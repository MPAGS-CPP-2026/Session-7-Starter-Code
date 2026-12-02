#include "ProcessCommandLine.hpp"
#include "TransformChar.hpp"

#include <cctype>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

int main(int argc, char* argv[])
{
    // Convert the command-line arguments into a more easily usable form
    const std::vector<std::string> cmdLineArgs{argv, argv + argc};

    // Options that might be set by the command-line arguments
    bool helpRequested{false};
    bool versionRequested{false};
    bool encrypt{false};
    std::string inputFile{""};
    std::string outputFile{""};
    std::ifstream in_file{""};
    std::ofstream out_file{""};
    std::string key{""};

    // Process command line arguments
    const bool cmdLineStatus{processCommandLine(
        cmdLineArgs, helpRequested, versionRequested, inputFile, outputFile, encrypt, key)};

    // Any failure in the argument processing means we can't continue
    // Use a non-zero return value to indicate failure
    if (!cmdLineStatus) {
        return 1;
    }

    // Handle help, if requested
    if (helpRequested) {
        // Line splitting for readability
        std::cout
            << "Usage: mpags-cipher [-h/--help] [--version] [-i <file>] [-o <file>]\n\n"
            << "Encrypts/Decrypts input alphanumeric text using classical ciphers\n\n"
            << "Available options:\n\n"
            << "  -h|--help        Print this help message and exit\n\n"
            << "  --version        Print version information\n\n"
            << "  -i FILE          Read text to be processed from FILE\n"
            << "                   Stdin will be used if not supplied\n\n"
            << "  -o FILE          Write processed text to FILE\n"
            << "                   Stdout will be used if not supplied\n\n"
            << "  --encrypt        Encrypt the message passed\n"
            << "  --decrypt        Decrypt the message passed\n"
            << "                   Default for en/decryption set to false (decryption)\n\n"
            << "  --key KEY        Provides a key to use for cypher\n\n"
            << std::endl;
        // Help requires no further action, so return from main
        // with 0 used to indicate success
        return 0;
    }

    // Handle version, if requested
    // Like help, requires no further action,
    // so return from main with zero to indicate success
    if (versionRequested) {
        std::cout << "0.1.0" << std::endl;
        return 0;
    }

    // Initialise variables
    char inputChar{'x'};
    std::string inputText;

    // Read in user input from stdin/file
    if (!inputFile.empty()) {
        in_file.open(inputFile);
        // warning if input file is broken
        if (!in_file.good()) {
            std::cerr << "[warning] file " << inputFile << " not good. using command line input instead." << std::endl;
        }
        else {
            // loop over each character from user input
            while (in_file >> inputChar) {
                inputText += transformChar(inputChar);
            }
            in_file.close();
        }
    }
    // for if no input file given or if input file is broken
    if (inputFile.empty() || !in_file.good()) {
        // loop over each character from user input if no file input given
        while (std::cin >> inputChar) {
            inputText += transformChar(inputChar);
        }
    }

    if (encrypt) {
        std::cout << "Encrypting not yet implemented" << std::endl;
    } else if (!encrypt) {
        std::cout << "Decrypting not yet implemented" << std::endl;
    } else {
        std::cerr << "Error with encryption flag (how did you get this its a boolean)" << std::endl;
    }

    if (key != "") {
        std::cout << "Key provided is: " << key << std::endl;
        std::cout << "Key usage not yet implemented" << std::endl;
    } else {
        std::cout << "No key provided" << std::endl;
        std::cout << "Key usage not yet implemented" << std::endl;
    }

    // Print out the transliterated text
    if (!outputFile.empty()) {
        out_file.open(outputFile);
        if (!out_file.good()) {
            std::cerr << "[warning] file " << inputFile << " not good. using command line input instead." << std::endl; 
        }
        else {
            out_file << inputText << std::endl;
            out_file.close();
        }
    }
    // for if no output file given or if broken
    if (outputFile.empty() || !out_file.good()) {
        std::cout << inputText << std::endl;
    }

    // No requirement to return from main, but we do so for clarity
    // and for consistency with other functions
    return 0;
}
