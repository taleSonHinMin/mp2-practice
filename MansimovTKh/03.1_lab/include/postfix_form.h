#ifndef _POSTFIX_FORM_
#define _POSTFIX_FORM_
#include <iostream>
#include <vector>
#include "token.h"

using namespace std;


vector<unique_ptr<Token>> tokenizer(const string& expression);



#endif