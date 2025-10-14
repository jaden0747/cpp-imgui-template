#pragma once
#include <cerrno>
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>
#include <sys/stat.h>
#include <sys/types.h>
using namespace std;

bool ReadFile(std::string file, std::string& fileContents, bool addLineTerminator = false);
long GetFileModTime(std::string file);
