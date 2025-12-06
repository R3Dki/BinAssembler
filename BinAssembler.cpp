#define VERSION_MAJOR 1
#define VERSION_MINOR 0
#define VERSION_PATCH 0

#include <iostream>
#include <fstream>
#include <string>

// Global Variables
std::string patternBuffer = "";
bool lineComment = false,
     blockComment = false;
// Global Variables

// Function Definitions
#define NOCHAR 127 // chars are signed so 255 won't work
#define PATTERN 126 // chars are signed so 254 won't work

char HexInterpreter(char in) {
    if (in >= '0' && in <= '9') {
        return in - '0';
    } else if (in >= 'a' && in <= 'f') {
        return in - 'a' + 10;
    } else if (in >= 'A' && in <= 'F') {
        return in - 'A' + 10;
    }
    return NOCHAR;
}

char BinAsmInterpreter(char in) {
    static bool repeatPattern = false,
                gettingRepetitionCount = false,
                lowerNibble = false;
    static unsigned long long repetitionCount = 0;
    static char outChar = 0;
    char out = 0;

    if (in == ';') { blockComment = true; return NOCHAR; }
    if (in == ':') { lineComment = true; return NOCHAR; }
    if (in == '@') {
        if (repeatPattern) {
            repeatPattern = false;
            if (gettingRepetitionCount && repetitionCount > 0 && patternBuffer.length() > 0) { // Finish pattern syntax.
                if (lowerNibble) patternBuffer += outChar; // If there's a dangling nibble, pad it with 0.
                std::string tempBuffer = patternBuffer;
                patternBuffer.clear();
                while (repetitionCount-- > 0) patternBuffer += tempBuffer;
                return PATTERN;
            }
        } else {
            repeatPattern = true;
            patternBuffer.clear();
            gettingRepetitionCount = false;
            repetitionCount = 0;
            lowerNibble = false;
        }
        return NOCHAR; // Discard any incomplete pattern info.
    }

    if (repeatPattern) {
        if (gettingRepetitionCount) {
            if (in >= '0' && in <= '9') repetitionCount = repetitionCount * 10 + (in - '0');
            return NOCHAR;
        } else {
            if (in == '-') { gettingRepetitionCount = true; return NOCHAR;}

            if ((out = HexInterpreter(in)) != NOCHAR) {
                if (lowerNibble) { // Since nibbles are parsed one at a time, they have to be combined.
                    outChar |= out;
                    lowerNibble = false;
                } else {
                    outChar |= out << 4;
                    lowerNibble = true;
                    return NOCHAR;
                }

                patternBuffer += outChar;
                outChar = 0;

                return NOCHAR;
            }
        }
    }

    return HexInterpreter(in);
}
// Function Definitions

// BinAssembler main
int main(int argc, char* argv[]) {
    if (argc != 3) { std::cout << "Wrong amount of arguments.\nUsage: binassembler <inputfile.doesntmatter> <outputfile.doesntmatter>" << std::endl; return 1;}

    std::ifstream input(argv[1], std::ios::binary);
    if (!input.is_open()) { std::cout << "Couldn't open input file." << std::endl; return 1; }
    std::ofstream output(argv[2], std::ios::binary);
    if (!output.is_open()) { std::cout << "Couldn't open output file." << std::endl; return 1; }

    
    bool lowerNibble = false;
    char outChar = 0, finalChar = 0, inChar = 0;
    while (!input.eof()) {
        input.get(inChar);

        if (lineComment) {
            if (inChar == '\n') lineComment = false;
            continue;
        }
        
        if (blockComment) {
            if (inChar == ';') blockComment = false;
            continue;
        }


        if ((outChar = BinAsmInterpreter(inChar)) == NOCHAR) continue; // If NOCHAR skip execution.
        
        if (outChar == PATTERN) { // If PATTERN append patternBuffer to output.
            output << patternBuffer;
            patternBuffer.clear();
            continue;
        }

        if (lowerNibble) { // Since nibbles are parsed one at a time, they have to be combined.
            finalChar |= outChar;
            lowerNibble = false;
        } else {
            finalChar |= outChar << 4;
            lowerNibble = true;
            continue;
        }
        
        output.put(finalChar);
        finalChar = 0;
    }
    if (lowerNibble) output.put(finalChar); // If there's a dangling nibble, output it. (if there's F at the input's eof there'll be F0 in the output)

    input.close();
    output.close();

    std::cout << "Output written into \"" << argv[2] << "\"." << std::endl;
}
// BinAssembler main