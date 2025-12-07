#pragma once
#include "optab.hpp"
#include "symtab.hpp"
#include "helper.hpp"
#include "reader.hpp"
#include "object_writter.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

const int MAX_MEMORY = (1<<20);

class pass2{
    private:
        // current address
        int locctr;

        //temporay address
        int tempLocctr = -1;

        //starting address
        int starting;

        //program length
        int proglen;

        //program name
        std::string progName;

        bool pass2Error;

        int base;

        //literal pool
        std::unordered_map<std::string, int> literalPool;

        //literal unassigned for object code
        std::vector<std::string> literalUnassigned;

        std::vector<int> locctrList;

        int locctrIndex;

        opTable optab;

        symTable symtab;

        reader readerPart;

        objectWritter pass2ObjectWriter;

        void handleOperation(std::string operation, std::vector<operandDetails> operandList);

        void handleStart();

        void handleWord(std::vector<operandDetails> operandList);

        void handleByte(std::vector<operandDetails> operandList);

        void handleRes(std::vector<operandDetails> operandList);

        void handleLtorg();

        void handleBase(std::vector<operandDetails> operandList);

        sym evaluateOperand(operandDetails operand);
        
    public:
        pass2(reader& r, opTable& o, symTable& s, std::vector<int> locctrList, 
            std::unordered_map<std::string, int> literalPool,
            std::string progName, int proglen, int starting, std::string filename);

        void startPass2();
        
};