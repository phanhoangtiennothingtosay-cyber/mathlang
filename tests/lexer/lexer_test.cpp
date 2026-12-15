#include "mathlang/lexer.hpp"
int main(){
    mathlang::Lexer lexer("A = 12; Print(A + 3)");
    const auto tokens=lexer.tokenize();
    if(tokens.size()<8)return 1;
    if(tokens.front().type!=mathlang::TokenType::Identifier)return 2;
    if(tokens[1].type!=mathlang::TokenType::Equal)return 3;
    if(tokens.back().type!=mathlang::TokenType::EndOfFile)return 4;
    return 0;
}
