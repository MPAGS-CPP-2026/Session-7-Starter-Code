#include "RunCaesarCipher.hpp"

#include <iostream>
#include <string>
#include <vector>

std::string runCaesarCipher(const std::string& inputText, const std::size_t key,
                            const bool encrypt)
{
    // Create the alphabet container and output string

    std::string alphabet{"ABCDEFGHIJKLMNOPQRSTUVWXYZ"};
    std::string outputText{""};
    std::size_t alphabetPosition{0};
    std::string extraDigit{""};

    // Loop over the input text

    for (size_t i = 0; i < inputText.length(); i++) {
        
        // For each character find the corresponding position in the alphabet

        alphabetPosition = 0;

        for (size_t j = 0; j < alphabet.length(); j++) {
            if (inputText[i] == alphabet[j]) {
                alphabetPosition = j;
                break;
            }
        }

        //extra digit to display positons as "09" etc so they're all the same length
        /*
        if (alphabetPosition < 10) {
            extraDigit = "0";
        } else {
            extraDigit = "";
        }

        std::cout << "Alphabet position of character " << inputText[i] << " is " << extraDigit << alphabetPosition << ".    ";
        */

        // Apply the shift (+ve or –ve depending on encrypt/decrypt)
        // to the position, handling correctly potential wrap-around

        //performs the en/decryption
        if (encrypt) {
            alphabetPosition += key;
        } else {
            alphabetPosition += 26-key;
        }

        //handles if the new position falls outside [0,25]
        alphabetPosition = alphabetPosition % 26;

        //std::cout << "New alphabet position of character " << inputText[i] << " is " << extraDigit << alphabetPosition << "." << std::endl;

        // Determine the new character and add it to the output string

        outputText += alphabet[alphabetPosition];

    }

    // Finally (after the loop), return the output string

    return outputText;
}