// Standard includes
#include <iostream>

namespace print {

    template<typename... Args>
    void errorln(const std::string& message, Args... args);

    template<typename... Args>
    void println(const std::string& message, Args... args);

} // namespace print

// Template implementation
#include "print.tpp"