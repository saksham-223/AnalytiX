#include "lexer.h"
#include <iostream>
#include <cctype>
#include <set>

using namespace std;

vector<pair<string,string>> lexicalAnalysis(string code)
{
    vector<pair<string,string>> tokens;

    set<string> keywords = {
        "int","float","if","else","while","for","return","printf","scanf"
    };

    string current = "";

    for(int i=0; i<code.length(); i++)
    {
        char c = code[i];

        // IDENTIFIER / KEYWORD
        if(isalpha(c) || c=='_')
        {
            current = "";
            while(i < code.length() && (isalnum(code[i]) || code[i]=='_'))
            {
                current += code[i];
                i++;
            }
            i--;

            if(keywords.count(current))
                tokens.push_back({"KEYWORD", current});
            else
                tokens.push_back({"IDENTIFIER", current});
        }

        // NUMBER
        else if(isdigit(c))
        {
            current = "";
            while(i < code.length() && isdigit(code[i]))
            {
                current += code[i];
                i++;
            }
            i--;

            tokens.push_back({"NUMBER", current});
        }

        // STRING LITERAL
        else if(c == '"')
        {
            current = "";
            current += c;
            i++;

            while(i < code.length() && code[i] != '"')
            {
                current += code[i];
                i++;
            }

            current += '"';

            tokens.push_back({"STRING", current});
        }

        // OPERATORS
        else if(c=='+' || c=='-' || c=='*' || c=='/' || 
                c=='=' || c=='<' || c=='>' || c=='!')
        {
            string op(1,c);

            // check double operators like ==, <=, >=
            if(i+1 < code.length() && code[i+1]=='=')
            {
                op += '=';
                i++;
            }

            tokens.push_back({"OPERATOR", op});
        }

        // SYMBOLS
        else if(c=='(' || c==')' || c=='{' || c=='}' ||
                c==';' || c==',' )
        {
            string sym(1,c);
            tokens.push_back({"SYMBOL", sym});
        }

        // IGNORE SPACE
        else if(isspace(c))
        {
            continue;
        }

        // UNKNOWN
        else
        {
            string unk(1,c);
            tokens.push_back({"UNKNOWN", unk});
        }
    }

    return tokens;
}