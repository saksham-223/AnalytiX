#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <vector>
#include <string>

using namespace std;

struct Symbol
{
    string name;
    string type;
    string scope;
    int line;
    string value;
};

vector<Symbol> buildSymbolTable(string code);

#endif