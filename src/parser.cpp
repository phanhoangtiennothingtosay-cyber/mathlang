#include "mathlang/parser.hpp"
#include <cctype>
#include <stdexcept>
#include <utility>
namespace mathlang {
namespace {
bool is_print_keyword(const std::string& name) {
    if(name.size()!=5)return false;
    const std::string expected="print";
    for(std::size_t i=0;i<5;++i)
        if(static_cast<char>(std::tolower(static_cast<unsigned char>(name[i])))!=expected[i])return false;
    return true;
}
}
Parser::Parser(const std::vector<Token>&t):tokens_(t){}
const Token& Parser::peek()const{static const Token empty{TokenType::EndOfFile,"",0};if(tokens_.empty())return empty;if(current_>=tokens_.size())return tokens_.back();return tokens_[current_];}
const Token& Parser::previous()const{static const Token empty{TokenType::EndOfFile,"",0};if(tokens_.empty()||current_==0)return empty;return tokens_[current_-1];}
const Token& Parser::advance(){if(!at_end())++current_;return previous();}
bool Parser::check(TokenType t)const{return !at_end()&&peek().type==t;}
bool Parser::match(TokenType t){if(!check(t))return false;advance();return true;}
bool Parser::at_end()const{return tokens_.empty()||current_>=tokens_.size()||tokens_[current_].type==TokenType::EndOfFile;}
void Parser::skip_separators(){while(match(TokenType::Semicolon)){}}
[[noreturn]]void Parser::error(const Token&t,const std::string&m)const{throw std::runtime_error("Parse error at position "+std::to_string(t.position)+": "+m);}
std::unique_ptr<Program> Parser::parse_program(){auto p=std::make_unique<Program>();skip_separators();while(!at_end()){p->statements.push_back(parse_statement());if(!at_end()&&!check(TokenType::Semicolon))error(peek(),"Expected ';' between statements.");skip_separators();}return p;}
std::unique_ptr<Statement> Parser::parse_statement(){
    if(check(TokenType::Identifier)&&is_print_keyword(peek().text)&&current_+1<tokens_.size()&&tokens_[current_+1].type==TokenType::LeftParen){
        advance();advance();auto v=parse_expression();if(!match(TokenType::RightParen))error(peek(),"Expected ')' after print argument.");return std::make_unique<PrintStatement>(std::move(v));
    }
    return parse_assignment_or_expression_statement();
}
std::unique_ptr<Statement> Parser::parse_assignment_or_expression_statement(){
    if(check(TokenType::Identifier)&&current_+1<tokens_.size()&&tokens_[current_+1].type==TokenType::Equal){
        auto name=advance().text;advance();auto value=parse_expression();return std::make_unique<AssignmentStatement>(name,std::move(value));
    }
    return std::make_unique<ExpressionStatement>(parse_expression());
}
std::unique_ptr<Expression> Parser::parse(){auto e=parse_expression();if(!at_end())error(peek(),"Unexpected token after expression.");return e;}
std::unique_ptr<Expression> Parser::parse_expression(){return parse_comparison();}
std::unique_ptr<Expression> Parser::parse_comparison(){
    auto e=parse_additive();while(match(TokenType::Equal)||match(TokenType::EqualEqual)||match(TokenType::NotEqual)||match(TokenType::Less)||match(TokenType::Greater)||match(TokenType::LessEqual)||match(TokenType::GreaterEqual)){
        auto op=previous().text;auto r=parse_additive();e=std::make_unique<BinaryExpression>(op,std::move(e),std::move(r));
    }return e;
}
std::unique_ptr<Expression> Parser::parse_additive(){
    auto e=parse_multiplicative();while(match(TokenType::Plus)||match(TokenType::Minus)){auto op=previous().text;auto r=parse_multiplicative();e=std::make_unique<BinaryExpression>(op,std::move(e),std::move(r));}return e;
}
std::unique_ptr<Expression> Parser::parse_multiplicative(){
    auto e=parse_unary();while(true){
        if(match(TokenType::Multiply)||match(TokenType::Divide)||match(TokenType::Modulo)){auto op=previous().text;auto r=parse_unary();e=std::make_unique<BinaryExpression>(op,std::move(e),std::move(r));continue;}
        const bool adjacent=previous().position+previous().text.size()==peek().position;
        const bool implicit=check(TokenType::Identifier)||check(TokenType::LeftParen)||(check(TokenType::Number)&&adjacent);
        if(implicit){auto r=parse_unary();e=std::make_unique<BinaryExpression>("*",std::move(e),std::move(r));continue;}break;
    }return e;
}
std::unique_ptr<Expression> Parser::parse_unary(){if(match(TokenType::Plus)||match(TokenType::Minus)){auto op=previous().text;return std::make_unique<UnaryExpression>(op,parse_unary());}return parse_power();}
std::unique_ptr<Expression> Parser::parse_power(){auto e=parse_postfix();if(match(TokenType::Power)){auto r=parse_unary();e=std::make_unique<BinaryExpression>("^",std::move(e),std::move(r));}return e;}
std::unique_ptr<Expression> Parser::parse_postfix(){auto e=parse_primary();while(match(TokenType::Factorial))e=std::make_unique<FactorialExpression>(std::move(e));return e;}
std::unique_ptr<Expression> Parser::parse_primary(){
    if(match(TokenType::Number)){try{return std::make_unique<NumberExpression>(math::Number(previous().text));}catch(const std::exception&){error(previous(),"Invalid numeric literal.");}}
    if(match(TokenType::Identifier)){
        auto name=previous().text;if(!match(TokenType::LeftParen))return std::make_unique<IdentifierExpression>(name);
        std::vector<std::unique_ptr<Expression>> args;if(!check(TokenType::RightParen)){do{args.push_back(parse_expression());}while(match(TokenType::Comma));}
        if(!match(TokenType::RightParen))error(peek(),"Expected ')' after function arguments.");return std::make_unique<CallExpression>(name,std::move(args));
    }
    if(match(TokenType::LeftParen)){auto e=parse_expression();if(!match(TokenType::RightParen))error(peek(),"Expected ')' after expression.");return e;}
    error(peek(),"Expected a number, identifier, or grouped expression.");
}
} // namespace mathlang
