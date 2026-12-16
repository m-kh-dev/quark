#pragma once

#include <sstream>
#include "parser.hpp"

struct Var{
    size_t stack_offset;
};

class Generator{
public:
    inline explicit Generator(NodeProg root) : root(root) {}

    void genExpr(const NodeExpr& expr){
        struct ExprVisitor {
            Generator* gen;
            void operator()(const NodeExprIntLit& intLit){
                gen->output << "    mov rax, " << intLit.int_lit.value.value() << "\n";
                gen->push("rax");
            }
            void operator()(const NodeExprIdntif& idntif){
                if(!gen->Vars.contains(idntif.idntif.value.value())){
                    std::cerr << "Error : undeclared identifier " << idntif.idntif.value.value() << "" << std::endl;
                    exit(EXIT_FAILURE);
                }
                const auto& var = gen->Vars.at(idntif.idntif.value.value());
                const size_t offset = gen->stack_size - var.stack_offset - 1;
                gen->push("QWORD [rsp + " + std::to_string(offset*8) + "]");
            }
        };

        ExprVisitor visitor{.gen = this};
        std::visit(visitor, expr.expr);

        
    }

    void genStmt(const NodeStmt& stmt){
        struct StmtVisitor {
            Generator* gen;
            void operator()(const NodeStmtExit& exitStmt){
                gen->genExpr(exitStmt.expr);
                gen->pop("rdi");
                gen->output << "    mov rax, 60\n";
                gen->output << "    syscall\n";
            }
            void operator()(const NodeStmtLet& letStmt){
                if(gen->Vars.contains(letStmt.idnt.value.value())){
                    std::cerr << "Error : identifier " << letStmt.idnt.value.value() << " already defined." << std::endl;
                    exit(EXIT_FAILURE);
                }
                gen->Vars.insert({letStmt.idnt.value.value(), Var{.stack_offset = gen->stack_size}});
                gen->genExpr(letStmt.expr);
            }
        };

        StmtVisitor visitor{.gen = this};
        std::visit(visitor, stmt.stmt);


    }

    void genProg(){
        output << "global _start\n_start:\n";
        
        for(const NodeStmt& stmt : root.statements){
            genStmt(stmt);
        }
        
        output << "    mov rax, 60\n";
        output << "    mov rdi, 0\n";
        output << "    syscall\n";
    }

    std::string generate(){
        genProg();
        return output.str();
    }
private:
    inline void push(const std::string& reg){
        output << "    push " << reg << std::endl;
        stack_size++;
    }

    inline void pop(const std::string& reg){
        output << "    pop " << reg << std::endl;
        stack_size--;
    }

    NodeProg root;
    std::stringstream output = {};
    size_t stack_size = 0;
    std::unordered_map<std::string, Var> Vars;
};