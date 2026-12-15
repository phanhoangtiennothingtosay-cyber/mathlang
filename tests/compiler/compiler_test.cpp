#include "mathlang/codegen/assembly_generator.hpp"
#include "mathlang/lexer.hpp"
#include "mathlang/parser.hpp"
#include <cassert>
#include <string>
int main(){mathlang::Lexer l("A = 1; Print(A + 2)");auto t=l.tokenize();mathlang::Parser p(t);auto x=p.parse_program();mathlang::codegen::AssemblyGenerator g;auto r=g.generate(*x);assert(r.success);assert(r.assembly.find(".arch armv8-a")!=std::string::npos);assert(r.assembly.find("bl ml_store")!=std::string::npos);assert(r.assembly.find("bl ml_binary")!=std::string::npos);assert(r.assembly.find("bl ml_runtime_status")!=std::string::npos);return 0;}
