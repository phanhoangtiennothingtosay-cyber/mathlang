#include "mathlang/runtime/io.hpp"
#include <ostream>
namespace mathlang::runtime::io {
void write_value(std::ostream&o,const Value&v){o<<v.to_string()<<'\n';}
void write_error(std::ostream&o,const char*m){o<<"Runtime Error: "<<(m?m:"unknown error")<<'\n';}
}
