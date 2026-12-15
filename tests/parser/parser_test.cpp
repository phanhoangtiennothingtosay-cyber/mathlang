#include "mathlang/lexer.hpp"
#include "mathlang/parser.hpp"
int main(){
    mathlang::Lexer lexer("A = 1; B = 2; Print(A + B)");
    const auto tokens=lexer.tokenize();
    mathlang::Parser parser(tokens);
    const auto program=parser.parse_program();
    if(!program||program->statements.size()!=3)return 1;
    if(!dynamic_cast<const mathlang::AssignmentStatement*>(program->statements[0].get()))return 2;
    if(!dynamic_cast<const mathlang::PrintStatement*>(program->statements[2].get()))return 3;
    return 0;
}
