#pragma once

#include <variant>
#include "tokenizer.hpp"

struct NodeExprIntLit{
    Token int_lit;
};

struct NodeExprIdntif{
    Token idntif;
};

struct NodeExpr{
    std::variant<NodeExprIntLit, NodeExprIdntif> expr;
};



struct NodeStmtExit{
    NodeExpr expr;
};

struct NodeStmtLet{
    Token idnt;
    NodeExpr expr;
};

struct NodeStmt{
    std::variant<NodeStmtExit, NodeStmtLet> stmt;
};

struct NodeProg{
    std::vector<NodeStmt> statements;
};
class Parser {
public:
    inline explicit Parser(std::vector<Token> tokens) : tokens(std::move(tokens)), index(0) {}

    std::optional<NodeExpr> parseExpr() {
        if (peek().has_value() && peek()->type == TokenType::int_lit) {
            return NodeExpr{.expr = NodeExprIntLit{.int_lit = consume()}};
        }else if (peek().has_value() && peek()->type == TokenType::idnt) {
            return NodeExpr{.expr = NodeExprIdntif{.idntif = consume()}};
        }
        return {};
    }

    std::optional<NodeStmt> parseStmt() {
        if (peek().has_value() && peek()->type == TokenType::exit) {
            if (auto exitNode = parseExit()) {
                return NodeStmt{.stmt = exitNode.value()};
            }
        } else if (peek().has_value() && peek()->type == TokenType::let) {
            if (auto letNode = parseLet()) {
                return NodeStmt{.stmt = letNode.value()};
            }
        }
        return {};
    }

    std::optional<NodeStmtExit> parseExit() {
        std::optional<NodeStmtExit> exitNode;
        if (peek().has_value() && peek()->type == TokenType::exit && peek(1).has_value() && peek(1)->type == TokenType::open_paren) {
            consume();
            consume();
            if (auto expr = parseExpr()) {
                exitNode = NodeStmtExit{.expr = expr.value()};
            }
        }
        if (peek().has_value() && peek().value().type == TokenType::close_paren) {
            consume();
        } else {
            std::cerr << "Expected )" << std::endl;
            exit(EXIT_FAILURE);
        }
        if (peek().has_value() && peek().value().type == TokenType::semi) {
            consume();
        } else {
            std::cerr << "Expected ;" << std::endl;
            exit(EXIT_FAILURE);
        }
        return exitNode;
    }

    std::optional<NodeStmtLet> parseLet() {
        std::optional<NodeStmtLet> letNode;
        if (peek().has_value() && peek()->type == TokenType::let && peek(1).has_value() && peek(1)->type == TokenType::idnt) {
            consume();
            if (peek().has_value() && peek()->type == TokenType::idnt) {
                Token idntToken = consume();
                if (peek().has_value() && peek()->type == TokenType::eq) {
                    consume();
                    if (auto expr = parseExpr()) {
                        letNode = NodeStmtLet{.idnt = idntToken, .expr = expr.value()};
                    }
                } else {
                    std::cerr << "Expected =" << std::endl;
                    exit(EXIT_FAILURE);
                }
            }
        }
        if (peek().has_value() && peek().value().type == TokenType::semi) {
            consume();
        } else {
            std::cerr << "Expected ;" << std::endl;
            exit(EXIT_FAILURE);
        }
        return letNode;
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

    

    const std::vector<Token> tokens;
    size_t index;
};
