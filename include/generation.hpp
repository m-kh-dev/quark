#pragma once

#include <sstream>
#include "parser.hpp"

class Generator{
public:
    inline explicit Generator(NodeExit root) : root(root) {}
    std::string generate() const{
        std::stringstream output;
        output << "global _start\n_start:\n";
        output << "    mov rax, 60\n";
        output << "    mov rdi, " << root.expr.int_lit.value.value() << "\n";
        output << "    syscall\n";
        return output.str();
    }
private:
    NodeExit root;
};