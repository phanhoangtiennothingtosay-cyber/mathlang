#include "mathlang/codegen/assembly_generator.hpp"
#include "mathlang/lexer.hpp"
#include "mathlang/parser.hpp"
#include <string>
int main(){
    mathlang::Lexer lexer("A = 1; Print(A + 2)");
    const auto tokens=lexer.tokenize();
    mathlang::Parser parser(tokens);
    const auto program=parser.parse_program();
    mathlang::codegen::AssemblyGenerator generator;
    const auto result=generator.generate(*program);
    if(!result.success)return 1;
    if(result.assembly.find(".arch armv8-a")==std::string::npos)return 2;
    if(result.assembly.find("bl ml_store")==std::string::npos)return 3;
    if(result.assembly.find("bl ml_binary")==std::string::npos)return 4;
    if(result.assembly.find("bl ml_runtime_status")==std::string::npos)return 5;
    return 0;
}
