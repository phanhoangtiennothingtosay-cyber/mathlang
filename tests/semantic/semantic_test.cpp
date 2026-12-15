#include "mathlang/lexer.hpp"
#include "mathlang/parser.hpp"
#include "mathlang/semantic.hpp"
int main(){
    mathlang::Lexer lexer("A = 1; Print(A + 2)");
    const auto tokens=lexer.tokenize();
    mathlang::Parser parser(tokens);
    const auto program=parser.parse_program();
    mathlang::SemanticAnalyzer semantic;
    return semantic.analyze(*program).valid?0:1;
}
