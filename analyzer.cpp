#include "analyzer.h"
#include <algorithm>

vector<string> findUnused(string code, vector<Symbol> table)
{
    vector<string> unused;

    for(auto s : table)
    {
        int count = 0;
        size_t pos = code.find(s.name);

        while(pos != string::npos)
        {
            count++;
            pos = code.find(s.name,pos+1);
        }

        if(count <= 1)
            unused.push_back(s.name);
    }

    return unused;
}

vector<string> securityCheck(string code)
{
    vector<string> issues;

    if(code.find("gets") != string::npos)
        issues.push_back("Unsafe function: gets()");

    if(code.find("strcpy") != string::npos)
        issues.push_back("Unsafe function: strcpy()");

    return issues;
}

int cyclomaticComplexity(string code)
{
    int complexity = 1;

    if(code.find("if") != string::npos)
        complexity++;

    if(code.find("for") != string::npos)
        complexity++;

    if(code.find("while") != string::npos)
        complexity++;

    return complexity;
}
