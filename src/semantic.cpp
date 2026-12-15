#include "mathlang/semantic.hpp"
#include <algorithm>
#include <cctype>
#include <iterator>
#include <utility>
namespace mathlang {
namespace {
std::string lower(std::string s) { for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c))); return s; }
bool zero_arg(const std::string& n) { return n=="pi"||n=="e"||n=="tau"||n=="goldenratio"||n=="golden_ratio"; }
bool known(const std::string& n) {
    static const char* names[]={"pi","e","tau","goldenratio","golden_ratio","abs","sqrt","cbrt","root","exp","ln","log","log10","log2","sin","cos","tan","asin","acos","atan","atan2","sind","sindeg","sin_deg","cosd","cosdeg","cos_deg","tand","tandeg","tan_deg","asind","asindeg","asin_deg","acosd","acosdeg","acos_deg","atand","atandeg","atan_deg","sinh","cosh","tanh","asinh","acosh","atanh","floor","ceil","ceiling","round","trunc","sign","min","max","pow","hypot","clamp","deg","rad","fact","factorial"};
    return std::any_of(std::begin(names),std::end(names),[&](const char* p){return n==p;});
}
bool arity(const std::string& n,std::size_t c) {
    if (zero_arg(n)) return c==0;
    if (n=="root"||n=="min"||n=="max"||n=="pow"||n=="hypot"||n=="atan2") return c==2;
    if (n=="clamp") return c==3;
    if (n=="log") return c==1||c==2;
    return c==1;
}
}
SemanticResult SemanticAnalyzer::analyze(const Expression& e) const { return analyze_expression(e); }
SemanticResult SemanticAnalyzer::analyze(const Program& p) const {
    for (const auto& s:p.statements) {
        if (const auto* a=dynamic_cast<const AssignmentStatement*>(s.get())) {
            if (a->target.empty()) return error("Assignment target cannot be empty.");
            auto r=analyze_expression(*a->value); if(!r.valid)return r;
            if(r.type==ValueType::Boolean)return error("Variable assignments currently require numeric values.");
        } else if (const auto* q=dynamic_cast<const PrintStatement*>(s.get())) {
            auto r=analyze_expression(*q->value); if(!r.valid)return r;
        } else if (const auto* e=dynamic_cast<const ExpressionStatement*>(s.get())) {
            auto r=analyze_expression(*e->expression); if(!r.valid)return r;
        } else return error("Program contains an unsupported statement.");
    }
    return valid(ValueType::Unknown);
}
SemanticResult SemanticAnalyzer::analyze_expression(const Expression& e) const {
    if(const auto*n=dynamic_cast<const NumberExpression*>(&e))return analyze_number(*n);
    if(const auto*n=dynamic_cast<const IdentifierExpression*>(&e))return analyze_identifier(*n);
    if(const auto*n=dynamic_cast<const UnaryExpression*>(&e))return analyze_unary(*n);
    if(const auto*n=dynamic_cast<const BinaryExpression*>(&e))return analyze_binary(*n);
    if(const auto*n=dynamic_cast<const CallExpression*>(&e))return analyze_call(*n);
    if(const auto*n=dynamic_cast<const FactorialExpression*>(&e))return analyze_factorial(*n);
    return error("Unknown expression.");
}
SemanticResult SemanticAnalyzer::analyze_number(const NumberExpression&) const{return valid(ValueType::Number);}
SemanticResult SemanticAnalyzer::analyze_identifier(const IdentifierExpression&) const{return valid(ValueType::Unknown);}
SemanticResult SemanticAnalyzer::analyze_unary(const UnaryExpression&e) const{
    auto r=analyze_expression(*e.operand);if(!r.valid)return r;
    if(r.type!=ValueType::Number&&r.type!=ValueType::Unknown)return error("Unary operator requires a numeric expression.");
    if(e.op!="+"&&e.op!="-")return error("Unsupported unary operator: "+e.op);
    return valid(ValueType::Number);
}
SemanticResult SemanticAnalyzer::analyze_binary(const BinaryExpression&e) const{
    auto l=analyze_expression(*e.left);if(!l.valid)return l;
    auto r=analyze_expression(*e.right);if(!r.valid)return r;
    const auto& o=e.op;
    const bool cmp=o=="="||o=="=="||o=="!="||o=="≠"||o=="<"||o==">"||o=="<="||o==">="||o=="≤"||o=="≥";
    const bool ln=l.type==ValueType::Number||l.type==ValueType::Unknown;
    const bool rn=r.type==ValueType::Number||r.type==ValueType::Unknown;
    if(!ln||!rn)return error(cmp?"Comparison operators require numeric operands.":"Arithmetic operators require numeric operands.");
    if(cmp)return valid(ValueType::Boolean);
    if(o!="+"&&o!="-"&&o!="*"&&o!="×"&&o!="/"&&o!="÷"&&o!="%"&&o!="^")return error("Unsupported binary operator: "+o);
    return valid(ValueType::Number);
}
SemanticResult SemanticAnalyzer::analyze_call(const CallExpression&e) const{
    const auto n=lower(e.callee);if(n.empty())return error("Function name cannot be empty.");
    if(!known(n))return error("Unknown math function: "+e.callee+".");
    if(!arity(n,e.arguments.size()))return error("Function '"+n+"' received the wrong number of arguments.");
    for(const auto&a:e.arguments){auto r=analyze_expression(*a);if(!r.valid)return r;if(r.type==ValueType::Boolean)return error("Math functions require numeric arguments.");}
    return valid(ValueType::Number);
}
SemanticResult SemanticAnalyzer::analyze_factorial(const FactorialExpression&e) const{
    auto r=analyze_expression(*e.operand);if(!r.valid)return r;
    if(r.type!=ValueType::Number&&r.type!=ValueType::Unknown)return error("Factorial requires a numeric expression.");
    return valid(ValueType::Number);
}
SemanticResult SemanticAnalyzer::error(std::string m) const{SemanticResult r;r.valid=false;r.type=ValueType::Unknown;r.error=std::move(m);return r;}
SemanticResult SemanticAnalyzer::valid(ValueType t) const{SemanticResult r;r.valid=true;r.type=t;return r;}
} // namespace mathlang
