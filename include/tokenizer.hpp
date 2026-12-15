#pragma once
#include <iostream>
#include <optional>
#include <vector>

enum class TokenType{
    exit,
    int_lit,
    idn_lit,
    semi
};

struct Token{
    TokenType type;
    std::optional<std::string> value;
};


void printToken(Token token){
    switch (token.type)
        {
        case TokenType::exit:
            std::cout << "EXT ";
            break;
        case TokenType::int_lit:
            std::cout << "INT: " << token.value.value() << " ";
            break;
        case TokenType::idn_lit:
            std::cout << "IDN: " << token.value.value() << " ";
            break;
        case TokenType::semi:
            std::cout << "SEMI" << std::endl;
            break;
        default:
            break;
    }
}

//lexer
class Tokenizer{
public:
    inline explicit Tokenizer(const std::string input)
        :input(input)
    {
    }
        
    inline std::vector<Token> tokenize(){
        std::string buf = "";
        std::vector<Token> tokens {};
        while(peek().has_value()){
            if(std::isdigit(peek().value())){
                buf.push_back(consume());
                while(peek().has_value() && std::isdigit(peek().value())){
                    buf.push_back(consume());
                }
                tokens.push_back(Token{TokenType::int_lit, buf});
                buf = "";
                continue;
            }
            else if(std::isalpha(peek().value())){
                buf.push_back(consume());
                while(peek().has_value() && std::isalpha(peek().value())){
                    buf.push_back(consume());
                    
                }
                if(buf == "exit"){
                    tokens.push_back(Token{TokenType::exit, {}});
                }else{
                    tokens.push_back(Token{TokenType::idn_lit, buf});
                }
                buf = "";
                continue;
            }
            else if(peek().value() == ';'){
                tokens.push_back(Token{TokenType::semi, {}});
                consume();
                continue;
            }
            else if(std::isspace(peek().value())){
                consume();
                continue;
            }
            else{
                std::cerr << "you messed up " << std::endl;
                exit(EXIT_FAILURE);
            }
        }
        index = 0;
        return tokens;
    }

private:

    std::optional<char> peek(int offset = 0) const {
        if(index + offset >= input.length()){
            return {};
        }
        return input.at(index + offset);
    }

    char consume(){
        return input.at(index++);
    }

    const std::string input;
    size_t index = 0;
};