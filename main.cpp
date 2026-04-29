#include <iostream>
#include <fstream>
#include <sstream>

#include "lexer.h"
#include "parser.h"
#include "symbol_table.h"
#include "analyzer.h"
#include "cfg.h"

using namespace std;

int main()
{
    // Open input file
    ifstream file("test_code/sample.c");

    if(!file)
    {
        cout<<"Error opening file\n";
        return 1;
    }

    // Read full code
    stringstream buffer;
    buffer << file.rdbuf();
    string code = buffer.str();

    // ---------------- LEXICAL ANALYSIS ----------------
    cout<<"----- LEXICAL ANALYSIS -----\n";

    auto tokens = lexicalAnalysis(code);

    for(auto t : tokens)
    {
        cout<<"< "<<t.first<<" , "<<t.second<<" >"<<endl;
    }

    // ---------------- SYNTAX CHECK ----------------
    cout<<"\n----- SYNTAX CHECK -----\n";
    cout<<syntaxCheck(code)<<endl;

    // ---------------- SYMBOL TABLE ----------------
    cout<<"\n----- SYMBOL TABLE -----\n";

    auto table = buildSymbolTable(code);

    cout<<"Name\tType\tScope\tLine\tValue\n";
    cout<<"-----------------------------------------\n";

    for(auto s : table)
    {
        cout<<s.name<<"\t"
            <<s.type<<"\t"
            <<s.scope<<"\t"
            <<s.line<<"\t"
            <<s.value<<"\n";
    }

    // ---------------- UNUSED VARIABLES ----------------
    cout<<"\n----- UNUSED VARIABLES -----\n";

    auto unused = findUnused(code, table);   // ✅ using your function

    if(unused.empty())
    {
        cout<<"No unused variables\n";
    }
    else
    {
        for(auto u : unused)
            cout<<"WARNING: "<<u<<" declared but not used\n";
    }

    // ---------------- SECURITY CHECK ----------------
    cout<<"\n----- SECURITY CHECK -----\n";

    auto issues = securityCheck(code);

    if(issues.empty())
    {
        cout<<"No security issues found\n";
    }
    else
    {
        for(auto i : issues)
            cout<<i<<endl;
    }

    // ---------------- COMPLEXITY ----------------
    cout<<"\n----- COMPLEXITY -----\n";

    cout<<"Cyclomatic Complexity: "<<cyclomaticComplexity(code)<<endl;

    // ---------------- CFG ----------------
    generateCFG(code);

    return 0;
}