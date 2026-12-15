#pragma once
#include <string>
namespace mathlang::runtime {
class RuntimeErrorState {
public:
    void set(std::string message);
    void clear() noexcept;
    bool has_error() const noexcept;
    const std::string& message() const noexcept;
private:
    bool has_error_=false;
    std::string message_;
};
}
