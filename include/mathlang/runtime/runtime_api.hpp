#pragma once
#include <cstddef>
extern "C" {
void* ml_number(const char* decimal_text);
void* ml_load(const char* variable_name);
void ml_store(const char* variable_name,void* value);
void* ml_unary(const char* operation,void* value);
void* ml_binary(const char* operation,void* left,void* right);
void* ml_call(const char* function_name,void* const* arguments,std::size_t count);
void ml_print(void* value);
int ml_runtime_status();
void ml_runtime_shutdown();
}
