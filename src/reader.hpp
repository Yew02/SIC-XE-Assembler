#pragma once
#include "optab.hpp"
#include "helper.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <regex>
#include <unordered_set>
#include <fstream>
#include <sstream>

const std::regex FREEFORMAT_REGEX0("(([\\w+])\\s+)?([\\w\\W]*)");
const std::regex FREEFORMAT_REGEX1("((\\w+)\\s+)?([\\+]?[a-zA-Z]+)\\s+([\\w\\W]*)");
const std::regex COMMENT_REGEX("\\.([\\w\\W]*)");

const std::regex LABEL_REGEX("([a-zA-Z][a-zA-Z0-9]*)?\\s*");
const std::regex OPERATION_REGEX("\\s*(\\+)?([a-zA-Z]+)\\s*");

const std::regex REGISTER_REGEX("\\s*[aAbBsStTlLfFxX]\\s*");
const std::regex LABEL_OPERAND_REGEX("\\s*([#@]?)([a-zA-Z][a-zA-Z0-9]*)\\s*");

const std::regex CBYTES_REGEX("\\s*([=]?)[Cc]\'([\\w\\W]+)\'\\s*");
const std::regex XBYTES_REGEX("\\s*([=]?)[Xx]\'([a-fA-F0-9]+)\'\\s*");
const std::regex NUMBER_REGEX("\\s*([=#@]?)([\\+\\-]?[0-9]+)\\s*");

const std::regex HEX_REGEX("\\s*([#@]?[0-9a-fA-F]+)\\s*");

const std::regex CURR_PC_REGEX("\\s*(\\*)\\s*");


const std::regex OPERAND_EXPRESSION_REGEX("\\s*([a-zA-Z][a-zA-Z0-9]*)\\s*([\\+\\-*\\/])\\s*([a-zA-Z][a-zA-Z0-9]*)");




const std::unordered_set<std::string> DIRECTIVE = {
    "START", "END", "BYTE", "WORD", "RESB", "RESW", "BASE", "NOBASE", "EQU", "LTORG", "ORG", "USE"
};

const std::unordered_set<std::string> USEDREGISTERS = {
    "A", "X", "L", "B", "S", "T", "F"
};

enum class operandType{
    noMatch,
    registerType,
    literalType,
    labelType,
    expressionType,
    posNumberType,
    numberType,
    hexType,
    xBytesType,
    cBytesType,
    currPCType
};

struct operandDetails{
    std::string operand;
    operandType type = operandType::noMatch;
    bool isIndexed = false;
    bool isIndirect = false;
    bool isImmediate = false;
};

bool isMemory(operandDetails operand);

class reader{
    private: 

        opTable optab;

        //class variables
        std::vector<std::string> assemblyCode;
        std::string operation;
        std::string operand;
        std::vector<operandDetails> operandList;
        std::string label;

        //curr line state
        bool isComment;
        bool isLabelValid;
        bool isOperationValid;
        bool isOperandValid;
        operandType currOperandType;

        //reader state
        bool fileOpenedError;
        int currLine;

        std::vector<std::string> splitComma(const std::string& str){
            std::vector<std::string> result;
            std::stringstream ss(str);
            std::string token;
            
            while (std::getline(ss, token, ',')) {
                if (!token.empty()) { // 過濾掉空元素
                    token = trim(token);
                    result.push_back(token);
                }
            }
            return result;
        }


    public:
        reader(opTable& optab, std::string filename);

        void readFile(std::string filename);
        bool hasNextLine();

        bool parse();
        
        bool validateLabel();
        bool validateOperation();

        std::string getOperation();
        std::string getOperand();
        std::string getLabel();

        int getOperandCount();

        std::vector<operandDetails> splitOperand(std::string msg);

        operandDetails defineOperandDetails(std::string operandInput);

        std::string printOutType(operandType type);

        operandType getLiteralType(std::string operand);

        std::vector<operandDetails> getOperandList();

        void resetState();

        bool fileOpened();

};


