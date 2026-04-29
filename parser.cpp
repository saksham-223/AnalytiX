#include "parser.h"
#include <stack>

string syntaxCheck(string code)
{
    stack<char> st;

    for(char c : code)
    {
        if(c=='(' || c=='{' || c=='[')
            st.push(c);

        if(c==')' || c=='}' || c==']')
        {
            if(st.empty())
                return "Syntax Error: Unmatched bracket";

            char top = st.top();
            st.pop();

            if((top=='(' && c!=')') ||
               (top=='{' && c!='}') ||
               (top=='[' && c!=']'))
                return "Syntax Error: Mismatched bracket";
        }
    }

    if(!st.empty())
        return "Syntax Error: Missing closing bracket";

    return "Syntax OK";
}