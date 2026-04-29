#include "symbol_table.h"
#include <sstream>
#include <iostream>

using namespace std;

vector<Symbol> buildSymbolTable(string code)
{
    vector<Symbol> table;

    stringstream ss(code);
    string line;
    int lineNumber = 1;

    while(getline(ss, line))
    {
        stringstream words(line);
        string word, prev;

        while(words >> word)
        {
            // Detect datatype
            if(word == "int" || word == "float" || word == "char")
            {
                string var;
                words >> var;

                Symbol s;
                s.type = word;

                // Remove special characters like ; or ,
                if(var.back() == ';' || var.back() == ',')
                    var.pop_back();

                s.name = var;
                s.scope = "global";   // simple version
                s.line = lineNumber;
                s.value = "-";

                table.push_back(s);

                // Check initialization
                string next;
                words >> next;

                if(next == "=")
                {
                    string val;
                    words >> val;

                    if(val.back() == ';')
                        val.pop_back();

                    table.back().value = val;
                }
            }
        }

        lineNumber++;
    }

    return table;
}