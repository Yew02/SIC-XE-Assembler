#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <algorithm>
#include <sstream>

std::string toUpperCase(const std::string& str);

bool isNumeric(const std::string& str);

std::string trim(const std::string& str);

std::string int2HexStr(int num, int width);

std::string ascii2HexStr(const std::string& str);

int hexStr2Int(const std::string& hexStr);

std::string int2bin(int num, int width);

int bin2int(const std::string& str);

std::string bin2hex(const std::string& str);

std::string str2hex(const std::string& str);