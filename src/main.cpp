#include "reader.hpp"
#include "pass1.hpp"
#include "pass2.hpp"

#define PROGRAM_VERSION "1.0.0"

int main(int argc, char *argv[]) {
    // -i input file
    // -o output file
    // -h help
    // -v version

    std::string inputFile;
    std::string outputFile;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-i" && i + 1 < argc) {
            inputFile = argv[++i];
        } else if (arg == "-o" && i + 1 < argc) {
            outputFile = argv[++i];
        } else if (arg == "-h") {
            std::cout << """Usage: program [options]\n"
                      "Options:\n"
                      "  -i <input_file>   Specify input file\n"
                      "  -o <output_file>  Specify output file\n"
                      "  -h                Show this help message\n"
                      "  -v                Show version information\n";
            return 0;
        } else if (arg == "-v") {
            std::cout << PROGRAM_VERSION << "\n";
            return 0;
        } else {
            std::cerr << "Unknown argument: " << arg << "\n";
            return 1;
        }
    }

    if (inputFile.empty() || outputFile.empty()) {
        std::cerr << "Error: Input and output files must be specified.\n";
        return 1;
    }

    // Initialize the opTable and symTable
    opTable myOpTable = opTable();

    symTable mySymTable = symTable();

    // Initialize the reader with the input file
    reader p(myOpTable, inputFile);

    // Initialize pass1 with the reader, opTable, and symTable
    pass1 myPass1(p, myOpTable, mySymTable);

    // Start pass1
    myPass1.startPass1();

    // Print the symbol table
    mySymTable.printSymTable();

    // Initialize pass2 with the reader, opTable, symTable, locctrList, literalPool, progName, proglen, and starting address
    pass2 myPass2(p, myOpTable, mySymTable, myPass1.getLocctrList(),
                  myPass1.getLiteralPool(), myPass1.getProgName(), 
                  myPass1.getProglen(), myPass1.getStarting(), outputFile);
    
    // Start pass2
    myPass2.startPass2();

    return 0;
}


