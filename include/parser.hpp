#pragma once
#include "tokenizer.hpp"

 
struct Node{};

struct NodeExpr : public Node{
    Token int_lit;
};

struct NodeExit : public Node{
    NodeExpr expr;

};


class Parser {
public:
    inline explicit Parser(std::vector<Token> tokens) : tokens(std::move(tokens)), index(0) {}

    std::optional<NodeExpr> parseExpr() {
        if (peek().has_value() && peek()->type == TokenType::int_lit) {
            return NodeExpr{.int_lit = consume()};
        }
        return {};
    }

    std::optional<NodeExit> parse() {
        std::optional<NodeExit> exitNode;
        while (peek().has_value()) {
            if (peek()->type == TokenType::exit) {
                consume();
                if (auto expr = parseExpr()) {
                    exitNode = NodeExit{.expr = expr.value()};
                }
            }

            if (peek().has_value() && peek().value().type == TokenType::semi) {
                consume();
            } else {
                std::cerr << "Expected semicolon after exit statement." << std::endl;
                exit(EXIT_FAILURE);
            }
        }
        return exitNode;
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
