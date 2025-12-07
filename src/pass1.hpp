#pragma once
#include "optab.hpp"
#include "reader.hpp"
#include "symtab.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>


class pass1{
    private:
        // current address
        int locctr;

        //temporay address
        int tempLocctr = -1;

        //starting address
        int starting = -1;

        bool hasEnd;

        std::vector<operandDetails> endOperand;

        //program length
        int proglen;

        std::string progName;

        bool pass1Error;

        //unassigned literal
        std::vector<operandDetails> unassignedLiteral;

        //literal pool
        std::unordered_map<std::string, int> literalPool;

        std::unordered_set<std::string> literalAssigned;

        std::vector<int> locctrList;

        opTable& optab;

        symTable& symtab;

        reader& readerPart;

    public:

        pass1(reader& r, opTable& o, symTable& s);

        void startPass1();

        //handle start directive
        void handleStart(std::string label, std::vector<operandDetails> operand);

        void handleWord(std::vector<operandDetails> operand);

        void handleRes(std::string operation, std::vector<operandDetails> operand);

        void handleByte(std::vector<operandDetails> operand);

        void handleOrg(std::vector<operandDetails> operand);
        
        void handleLtorg();

        void handleEqu(std::string label , std::vector<operandDetails> operand);

        void handleOperation(std::string operation, std::vector<operandDetails> operand);

        void handleEnd(std::vector<operandDetails> operand);

        bool validatorInstructionOperand(std::string operation, std::vector<operandDetails> operandList);

        std::vector<int> getLocctrList();

        std::unordered_map<std::string, int> getLiteralPool();

        std::string getProgName();

        int getProglen();

        int getStarting();
};


