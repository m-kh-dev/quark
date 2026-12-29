#pragma once
#include <iostream>
#include <optional>
#include <vector>
#include <map>
#include <unordered_map>
#include <variant>

enum class TokenType{
    exit,
    int_lit,
    idnt,
    semi,
    open_paren,
    close_paren,
    let,
    eq,
    plus,
    star,
    neg,
    slash,
    constant
};

struct Token{
    TokenType type;
    std::optional<std::string> value;
};

const std::unordered_map<std::string, TokenType> keywords = {
    {"exit", TokenType::exit},
    {"let", TokenType::let},
    {"let", TokenType::let},
    {"const", TokenType::constant}
};

const std::unordered_map<std::string, TokenType> symbols = {
    {";", TokenType::semi},
    {"(", TokenType::open_paren},
    {")", TokenType::close_paren},
    {"=", TokenType::eq},
    {"+", TokenType::plus},
    {"*", TokenType::star},
    {"-", TokenType::neg},
    {"/", TokenType::slash}
};

//this acts as a check for a token being an operator and as a check for precidence
std::optional<int> getOpratorPrecidence(TokenType OP){
    switch (OP)
    {
    case TokenType::plus:
    case TokenType::neg:
        return 0;
        break;
    case TokenType::star:
    case TokenType::slash:
        return 1;
        break;
    default:
        return {};
        break;
    }
}

void printToken(const Token& token){
    std::cout << "Token Type : ";
    switch(token.type){
        case TokenType::exit:
            std::cout << "exit";
            break;
        case TokenType::int_lit:
            std::cout << "int_lit";
            break;
        case TokenType::idnt:
            std::cout << "idnt";
            break;
        case TokenType::semi:
            std::cout << "semi";
            break;
        case TokenType::open_paren:
            std::cout << "open_paren";
            break;
        case TokenType::close_paren:
            std::cout << "close_paren";
            break;
        case TokenType::let:
            std::cout << "let";
            break;
        case TokenType::eq:
            std::cout << "eq";
            break;
        case TokenType::plus:
            std::cout << "+";
            break;
        case TokenType::star:
            std::cout << "*";
            break;
        case TokenType::neg:
            std::cout << "-";
            break;
        case TokenType::slash:
            std::cout << "/";
            break;
    }
    if(token.value.has_value()){
        std::cout << " [" << token.value.value() << "]";
    }
    std::cout << std::endl;
}

std::string tokenTypeToString(TokenType type){
    switch(type){
        case TokenType::exit:
            return "exit";
        case TokenType::int_lit:
            return "int_lit";
        case TokenType::idnt:
            return "idnt";
        case TokenType::semi:
            return "semi";
        case TokenType::open_paren:
            return "open_paren";
        case TokenType::close_paren:
            return "close_paren";
        case TokenType::let:
            return "let";
        case TokenType::eq:
            return "eq";
    }
    return "";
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
            // integer literals
            if(std::isdigit(peek().value())){
                buf.push_back(consume());
                while(peek().has_value() && std::isdigit(peek().value())){
                    buf.push_back(consume());
                }
                tokens.push_back(Token{TokenType::int_lit, buf});
                buf = "";
                continue;
            }
            // identifiers and keywords
            else if(std::isalpha(peek().value())){
                buf.push_back(consume());
                while(peek().has_value() && std::isalpha(peek().value())){
                    buf.push_back(consume());
                    
                }
                if(keywords.find(buf) != keywords.end()){
                    tokens.push_back(Token{keywords.at(buf), {}});
                }else{
                    tokens.push_back(Token{TokenType::idnt, buf});
                }
                buf = "";
                continue;
            }
            // symbols
            else if(peek().has_value() && symbols.find(std::string(1, peek().value())) != symbols.end()){
                tokens.push_back(Token{symbols.at(std::string(1, peek().value())), {}});
                consume();
                continue;
            }
            // whitespace
            else if(std::isspace(peek().value())){
                consume();
                continue;
            }
            // unknown character(s)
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