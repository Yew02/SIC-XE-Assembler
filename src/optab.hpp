#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

struct InstructionInfo {
    int format;  // 指令格式
    std::string opcode;  // opcode
    int operandCount;    // operand 數量
    std::string operandType;  // operand 類型 (rr, r, rn, m)

    //InstructionInfo(int format, std::string opcode, int operandCount, std::string operandType) : format(format), opcode(opcode), operandCount(operandCount), operandType(operandType) {}
};

class opTable{
    private:
        std::unordered_map<std::string, InstructionInfo> OPTAB;
    
    public:
        opTable();

        ~opTable();

        bool isOpcode(std::string mnemonic);

        int getInstructionFormat(std::string mnemonic);

        std::string getInstructionOpcode(std::string mnemonic);

        int getInstructionOperandCount(std::string mnemonic);

        std::string getInstructionOperandType(std::string mnemonic);

        void printTable();
};