#include "mathlang/lexer.hpp"
#include <cassert>
int main(){mathlang::Lexer l("A = 12; Print(A + 3)");auto t=l.tokenize();assert(t.size()>=8);assert(t.front().type==mathlang::TokenType::Identifier);assert(t[1].type==mathlang::TokenType::Equal);assert(t.back().type==mathlang::TokenType::EndOfFile);return 0;}
