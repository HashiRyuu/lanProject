#include <fstream>
#include <string>
#include <iostream>
#include "Lexer.h"

using namespace std;

int main(int argc, char *argv[])
{
    read code;

    if (argc < 2) {
        cerr << "Usage: hashi <program file>\n";
        return 1;
    }

    string name = argv[1];
    ifstream file(name);
    if (!file) {
        cerr << "Could not open file\n";
        return 1;
    }

    string line;
    size_t lineNumber = 0;
    bool hadError = false;
    while (getline(file, line)) {
        ++lineNumber;
        try {
            code.decide(line);
        } catch (const runtime_error& error) {
            cerr << name << ":" << lineNumber << ": " << error.what() << "\n";
            hadError = true;
        }
    }

    if (file.bad()) {
        cerr << "Could not finish reading " << name << "\n";
        return 1;
    }

    return hadError ? 1 : 0;
}
