#include "mathlang/lexer.hpp"
#include "mathlang/parser.hpp"
#include "mathlang/semantic.hpp"
#include <cassert>
int main(){mathlang::Lexer l("A = 1; Print(A + 2)");auto t=l.tokenize();mathlang::Parser p(t);auto x=p.parse_program();mathlang::SemanticAnalyzer s;assert(s.analyze(*x).valid);return 0;}
