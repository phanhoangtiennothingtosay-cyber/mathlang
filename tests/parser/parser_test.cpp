#include "mathlang/lexer.hpp"
#include "mathlang/parser.hpp"
#include <cassert>
int main(){mathlang::Lexer l("A = 1; B = 2; Print(A + B)");auto t=l.tokenize();mathlang::Parser p(t);auto x=p.parse_program();assert(x&&x->statements.size()==3);assert(dynamic_cast<const mathlang::AssignmentStatement*>(x->statements[0].get()));assert(dynamic_cast<const mathlang::PrintStatement*>(x->statements[2].get()));return 0;}
