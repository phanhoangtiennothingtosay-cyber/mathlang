#include "mathlang/lexer.hpp"
#include "mathlang/parser.hpp"
#include "mathlang/runtime.hpp"
#include <cassert>
#include <sstream>
int main(){mathlang::Lexer l("A = 1; B = 2; Print(A + B)");auto t=l.tokenize();mathlang::Parser p(t);auto x=p.parse_program();mathlang::Runtime r;std::ostringstream o;auto q=r.execute(*x,o);assert(q.valid);assert(o.str()=="3\n");return 0;}
