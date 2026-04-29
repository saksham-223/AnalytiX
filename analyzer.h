#ifndef ANALYZER_H
#define ANALYZER_H

#include <vector>
#include <string>
#include "symbol_table.h"

using namespace std;

vector<string> findUnused(string code, vector<Symbol> table);

vector<string> securityCheck(string code);

int cyclomaticComplexity(string code);

#endif