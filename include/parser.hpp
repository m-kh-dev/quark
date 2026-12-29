#pragma once

#include "tokenizer.hpp"
#include "arena.hpp"

struct NodeLiteralInt{
    Token int_lit;
};

struct NodeLiteral
{
    std::variant<NodeLiteralInt*> literal;
};

struct NodeExpr;

struct NodeTermIdntif{
    Token idntif;
};

struct NodeTermParen{
    NodeExpr* expr;
};

struct NodeTermLit{
    NodeLiteral* lit;
};

struct NodeTerm{
    std::variant<NodeTermIdntif*, NodeTermLit*, NodeTermParen*> val;
};



struct NodeBinExprAdd{
    NodeExpr* lhs;
    NodeExpr* rhs;
};

struct NodeBinExprMult{
    NodeExpr* lhs;
    NodeExpr* rhs;
};

struct NodeBinExprSub{
    NodeExpr* lhs;
    NodeExpr* rhs;
};

struct NodeBinExprDiv{
    NodeExpr* lhs;
    NodeExpr* rhs;
};

struct NodeBinExpr{
    std::variant<NodeBinExprAdd*, NodeBinExprMult*, NodeBinExprSub*, NodeBinExprDiv*> op;
};

struct NodeExpr{
    std::variant<NodeTerm*, NodeBinExpr*> expr;
};

struct NodeStmtExit{
    NodeExpr* expr;
};

struct NodeStmtLet{
    Token idnt;
    NodeExpr* expr;
};

struct NodeStmtConst{
    Token idnt;
    NodeLiteral* lit;
};

struct NodeStmt{
    std::variant<NodeStmtExit*, NodeStmtLet*, NodeStmtConst*> stmt;
};

struct NodeProg{
    std::vector<NodeStmt*> statements;
};

class Parser {
public:
    inline explicit Parser(std::vector<Token> tokens) : tokens(std::move(tokens)), index(0), allocator(1024 * 1024 * 4) {}
    //i hate the entierty of this parser
    std::optional<NodeExpr*> parseExpr(int min_prec = 0) {
        auto lhs_term = parseTerm();
        if(!lhs_term.has_value()) {return {};}

        auto expr_lhs = allocator.alloc<NodeExpr>();
        expr_lhs->expr = lhs_term.value();

        while(true){
            std::optional<Token> curr_tok = peek();
            if(!curr_tok.has_value()){
                break;
            }
            auto prec = getOpratorPrecidence(curr_tok->type);
            if(!prec.has_value() || prec.value() < min_prec){
                break;
            }
            consume();

            int next_prec_value = prec.value() + 1; //TODO implement left-hand accociativity
            auto expr_rhs = parseExpr(next_prec_value);
            auto expr_lhs2 = allocator.alloc<NodeExpr>();
            expr_lhs2->expr = lhs_term.value();
            if(!expr_rhs.has_value()){
                std::cerr << "couldn't parse expression" << std::endl;
                exit(EXIT_FAILURE);
            }
            expr_lhs2->expr = expr_lhs->expr;
            
            if(auto bin_expr = parseBinExpr(expr_lhs2,expr_rhs.value(),curr_tok->type)){
                expr_lhs->expr = bin_expr.value();
            }else{
                std::cerr << "unsupported operation" << std::endl;
                exit(EXIT_FAILURE);
            }
        }
        return expr_lhs;
    }

    std::optional<NodeLiteral*> parseLit(){
        if (auto int_lit = tryConsume(TokenType::int_lit)) {
            auto literal_int = allocator.alloc<NodeLiteralInt>(); 
            literal_int->int_lit = int_lit.value();
            auto literal = allocator.alloc<NodeLiteral>();
            literal->literal = literal_int;
            return literal;
        }
        return {};
    }

    std::optional<NodeTerm*> parseTerm(){
        if (auto literal = parseLit()) {
            auto term_literal = allocator.alloc<NodeTermLit>(); 
            term_literal->lit = literal.value();
            auto term = allocator.alloc<NodeTerm>();
            term->val = term_literal;
            return term;
        }else if (auto identifier = tryConsume(TokenType::idnt)) {
            auto term_identifier = allocator.alloc<NodeTermIdntif>(); 
            term_identifier->idntif = identifier.value();
            auto term = allocator.alloc<NodeTerm>();
            term->val = term_identifier;
            return term;
        }else if(tryConsume(TokenType::open_paren).has_value()){
            if(auto expr = parseExpr()){
                if(tryConsume(TokenType::close_paren).has_value()){
                    auto term_paren_expr = allocator.alloc<NodeTermParen>(); 
                    term_paren_expr->expr = expr.value();
                    auto term = allocator.alloc<NodeTerm>();
                    term->val = term_paren_expr;
                    return term;
                }
            }
        }
        return {};
    }

    std::optional<NodeBinExpr*> parseBinExpr(NodeExpr*& lhs,NodeExpr*& rhs, TokenType op){
        auto bin_expr = allocator.alloc<NodeBinExpr>();
        if(op == TokenType::plus){
            auto add_expr = allocator.alloc<NodeBinExprAdd>();
            add_expr->lhs = lhs;
            add_expr->rhs = rhs;
            bin_expr->op = add_expr;
        }else 
        if(op == TokenType::star){
            auto mult_expr = allocator.alloc<NodeBinExprMult>();
            mult_expr->lhs = lhs;
            mult_expr->rhs = rhs;
            bin_expr->op = mult_expr;
        }else 
        if(op == TokenType::neg){
            auto sub_expr = allocator.alloc<NodeBinExprSub>();
            sub_expr->lhs = lhs;
            sub_expr->rhs = rhs;
            bin_expr->op = sub_expr;
        }else 
        if(op == TokenType::slash){
            auto div_expr = allocator.alloc<NodeBinExprDiv>();
            div_expr->lhs = lhs;
            div_expr->rhs = rhs;
            bin_expr->op = div_expr;
        }else{
            std::cerr << "unsupported operation" << std::endl;
            exit(EXIT_FAILURE);
        }
        return bin_expr;
    }

    std::optional<NodeStmt*> parseStmt() { //make note that we consume the first token being the statement name
        if (tryConsume(TokenType::exit)) {
            if (auto exitNode = parseExit()) {
                auto stmt = allocator.alloc<NodeStmt>();
                stmt->stmt = exitNode.value();
                return stmt;
            }
        } else if (tryConsume(TokenType::let)) {
            if (auto letNode = parseLet()) {
                auto stmt = allocator.alloc<NodeStmt>();
                stmt->stmt = letNode.value();
                return stmt;
            }
        } else if (tryConsume(TokenType::constant)) {
            if (auto constNode = parseConst()) {
                auto stmt = allocator.alloc<NodeStmt>();
                stmt->stmt = constNode.value();
                return stmt;
            }
        }
        return {};
    }

    std::optional<NodeStmtExit*> parseExit() {
        std::optional<NodeStmtExit*> exitNode;
        if (tryConsume(TokenType::open_paren)) {
            if (auto expr = parseExpr()) {
                exitNode = allocator.alloc<NodeStmtExit>();
                exitNode.value()->expr = expr.value();
            }
        }
        tryConsume(TokenType::close_paren, "Expected )");
        tryConsume(TokenType::semi, "Expected ;");
        return exitNode;
    }

    std::optional<NodeStmtLet*> parseLet() {
        std::optional<NodeStmtLet*> letNode;
        if (auto idntToken = tryConsume(TokenType::idnt)) {
            tryConsume(TokenType::eq, "Expected =");
            if (auto expr = parseExpr()) {
                letNode = allocator.alloc<NodeStmtLet>();
                letNode.value()->expr = expr.value();
                letNode.value()->idnt = idntToken.value();
            }
        }

        tryConsume(TokenType::semi, "Expected ;");

        return letNode;
    }

    std::optional<NodeStmtConst*> parseConst() {
        std::optional<NodeStmtConst*> constNode;
        if (auto idntToken = tryConsume(TokenType::idnt)) {
            tryConsume(TokenType::eq, "Expected =");
            if (auto lit = parseLit()) {
                constNode = allocator.alloc<NodeStmtConst>();
                constNode.value()->lit = lit.value();
                constNode.value()->idnt = idntToken.value();
            }
        }

        tryConsume(TokenType::semi, "Expected ;");

        return constNode;
    }

    std::optional<NodeProg> parse() {
        NodeProg prog;
        while (peek().has_value()) {
            if (auto stmt = parseStmt()) {
                prog.statements.push_back(stmt.value());
            } else {
                std::cerr << "Error: Unexpected token" << std::endl;
                exit(EXIT_FAILURE);
            }
        }
        return prog;
    }
private:

    inline std::optional<Token> peek(int offset = 0) const{
        if(index + offset >= tokens.size()){
            return {};
        }
        return tokens.at(index + offset);
    }

    inline Token consume(){
        return tokens.at(index++);
    }

    inline std::optional<Token> tryConsume(TokenType type){
        if (peek().has_value() && peek().value().type == type)
        {
            return consume();
        }else{
            return {};
        }
    }

    inline Token tryConsume(TokenType type, const std::string& err_msg){
        if (peek().has_value() && peek().value().type == type)
        {
            return consume();
        }else{
            std::cerr << err_msg << std::endl;
            exit(EXIT_FAILURE);
        }
    }

    const std::vector<Token> tokens;
    size_t index;
    ArenaAllocator allocator;
};
