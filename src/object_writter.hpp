#pragma once

#include "helper.hpp"
#include <iostream>
#include <fstream>


enum recordType: char{
    HEADER = 'H',
    TEXT = 'T',
    MODIFICATION = 'M',
    END = 'E',
    UNDEFINED = 'U'
};

class objectWritter {
        private:
        std::ofstream outputFile;
        std::string currRecord;
        recordType currRecrodType;
        int currRecordLength ;
        bool objectWritterError = false;

        std::vector<int> modifacationAddressList;

        bool isCurrTextRecordLengthExceed(int currAddress, int nextAddress);

        void writeCurrRecord2File();

        void resetCurrRecord();

        std::string combineOpcodeFlags(std::string opcode, std::string flags);
    
    public:
        objectWritter(std::string filename);

        void writeNewTextRecord(std::string startingAddress);

        void writeHeader(std::string programName, std::string startingAddress, std::string prolen);

        void writeCurrTextRecord(std::string operand, int currAddress, int nextAddress);

        //text record for format 1,2
        void writeCurrTextRecord(std::string opcode, std::string operand, int currAddress, int nextAddress);

        //text record for format 3,4
        void writeCurrTextRecord(std::string opcode, std::string flag, std::string operand, int currAddress, int nextAddress);

        void endCurrTextRecord(int endAddress, int nextAddress);

        void addModificationList(int address);
        
        void writeModificationRecord();  

        void writeEndRecord(std::string endAddress);

        void addObjectCodeLen(std::string len);

        void closeOutputFile();

        bool objectWritterHasError();
};