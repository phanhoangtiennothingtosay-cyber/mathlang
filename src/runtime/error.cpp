#include "mathlang/runtime/error.hpp"
#include <utility>
namespace mathlang::runtime {
void RuntimeErrorState::set(std::string m){has_error_=true;message_=std::move(m);}
void RuntimeErrorState::clear()noexcept{has_error_=false;message_.clear();}
bool RuntimeErrorState::has_error()const noexcept{return has_error_;}
const std::string& RuntimeErrorState::message()const noexcept{return message_;}
}
