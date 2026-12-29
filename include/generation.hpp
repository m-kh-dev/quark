#pragma once

#include <sstream>
#include <cassert>
#include "parser.hpp"
#include <unordered_set>

struct Var{
    size_t stack_offset;
};

class Generator{
public:
    inline explicit Generator(NodeProg root) : root(root) {}

    void genLit(const NodeLiteral* lit){
        struct LitVisitor {
            Generator* gen;
            void operator()(const NodeLiteralInt* intLit){
                gen->output << "    mov rax, " << intLit->int_lit.value.value() << "\n";
                gen->push("rax");
            }
        };

        LitVisitor visitor{.gen = this};
        std::visit(visitor, lit->literal);
    }

    void genTerm(const NodeTerm* term){
        struct TermVisitor {
            Generator* gen;
            void operator()(const NodeTermLit* literal){
                gen->genLit(literal->lit);
            }
            void operator()(const NodeTermIdntif* idntif){
                if(gen->vars.contains(idntif->idntif.value.value())){
                    const auto& var = gen->vars.at(idntif->idntif.value.value());
                    const size_t offset = gen->stack_size - var.stack_offset - 1;
                    gen->push("QWORD [rsp + " + std::to_string(offset*8) + "]");
                }else if(gen->consts.contains(idntif->idntif.value.value())){
                    gen->push("QWORD [" + idntif->idntif.value.value() +"]");
                }else{
                    std::cerr << "Error : undeclared identifier " << idntif->idntif.value.value() << "" << std::endl;
                    exit(EXIT_FAILURE);
                }
                
            }
            void operator()(const NodeTermParen* paren){
                gen->genExpr(paren->expr);
            }
        };

        TermVisitor visitor{.gen = this};
        std::visit(visitor, term->val);
    }

    void genExpr(const NodeExpr* expr){
        struct ExprVisitor {
            Generator* gen;
            void operator()(const NodeTerm* term){
                gen->genTerm(term);
            }
            void operator()(const NodeBinExpr* BinExpr){
                gen->genBinExpr(BinExpr);
            }
        };

        ExprVisitor visitor{.gen = this};
        std::visit(visitor, expr->expr);

        
    }

    void genStmt(const NodeStmt* stmt){
        struct StmtVisitor {
            Generator* gen;
            void operator()(const NodeStmtExit* exitStmt){
                gen->genExpr(exitStmt->expr);
                gen->pop("rdi");
                gen->output << "    mov rax, 60\n";
                gen->output << "    syscall\n";
            }
            void operator()(const NodeStmtLet* letStmt){
                if(gen->vars.contains(letStmt->idnt.value.value())){
                    std::cerr << "Error : identifier " << letStmt->idnt.value.value() << " already defined." << std::endl;
                    exit(EXIT_FAILURE);
                }
                gen->vars.insert({letStmt->idnt.value.value(), Var{.stack_offset = gen->stack_size}});
                gen->genExpr(letStmt->expr);
            }
            void operator()(const NodeStmtConst* ConstStmt){
                if(gen->vars.contains(ConstStmt->idnt.value.value())){
                    std::cerr << "Error : identifier " << ConstStmt->idnt.value.value() << " already defined." << std::endl;
                    exit(EXIT_FAILURE);
                }
                gen->consts.insert({ConstStmt->idnt.value.value(), ConstStmt->lit});
            }
        };

        StmtVisitor visitor{.gen = this};
        std::visit(visitor, stmt->stmt);


    }

    void genConst(NodeLiteral*& literal){
        struct ConstVisitor {
            Generator* gen;
            void operator()(const NodeLiteralInt* int_lit){
                gen->output << "db " << int_lit->int_lit.value.value() << "\n";
            }
        };

        ConstVisitor visitor{.gen = this};
        std::visit(visitor, literal->literal);
    }

    void genConsts(){   
            output << "segment .rodata\n";
            for (auto& it: consts) {
                output << it.first << ":";
                genConst(it.second);
            }
    }

    void genProg(){
        output << "segment .text\nglobal _start\n_start:\n";
        
        for(const NodeStmt* stmt : root.statements){
            genStmt(stmt);
        }
        
        output << "    mov rax, 60\n";
        output << "    mov rdi, 0\n";
        output << "    syscall\n";
        
        genConsts();
    }

    void genBinExpr(const NodeBinExpr* BinExpr){
        struct OpVisitor {
            Generator* gen;
            void operator()(const NodeBinExprAdd* add){
                gen->genExpr(add->rhs);
                gen->genExpr(add->lhs);
                gen->pop("rax");
                gen->pop("rbx");
                gen->output << "    add rax, rbx\n";
                gen->push("rax");
            }
            void operator()(const NodeBinExprMult* mult){
                gen->genExpr(mult->rhs);
                gen->genExpr(mult->lhs);
                gen->pop("rax");
                gen->pop("rbx");
                gen->output << "    mul rbx\n";
                gen->push("rax");
            }
            void operator()(const NodeBinExprSub* sub){
                gen->genExpr(sub->rhs);
                gen->genExpr(sub->lhs);
                gen->pop("rax");
                gen->pop("rbx");
                gen->output << "    sub rax, rbx\n";
                gen->push("rax");
            }
            void operator()(const NodeBinExprDiv* div){
                gen->genExpr(div->rhs);
                gen->genExpr(div->lhs);
                gen->pop("rax");
                gen->pop("rbx");
                gen->output << "    div rbx\n";
                gen->push("rax");
            }
        };
        OpVisitor visitor{.gen = this};
        std::visit(visitor, BinExpr->op);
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
    std::unordered_map<std::string, Var> vars;
    std::unordered_map<std::string, NodeLiteral*> consts;
};