#include "mathlang/lexer.hpp"
#include "mathlang/parser.hpp"
#include "mathlang/runtime.hpp"
#include <sstream>
int main(){
    mathlang::Lexer lexer("A = 1; B = 2; Print(A + B)");
    const auto tokens=lexer.tokenize();
    mathlang::Parser parser(tokens);
    const auto program=parser.parse_program();
    mathlang::Runtime runtime;
    std::ostringstream output;
    const auto result=runtime.execute(*program,output);
    if(!result.valid)return 1;
    if(output.str()!="3\n")return 2;
    return 0;
}
