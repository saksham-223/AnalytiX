#include <iostream>
#include <string>

using namespace std;

void generateCFG(string code)
{
    cout<<"\n----- CONTROL FLOW GRAPH -----\n";

    cout<<"START\n";

    if(code.find("if") != string::npos)
    {
        cout<<"  |\n";
        cout<<"  v\n";
        cout<<"IF CONDITION\n";
        cout<<" /      \\\n";
        cout<<"TRUE    FALSE\n";
    }

    if(code.find("while") != string::npos)
    {
        cout<<"  |\n";
        cout<<"WHILE LOOP\n";
    }

    cout<<"  |\n";
    cout<<"END\n";
}