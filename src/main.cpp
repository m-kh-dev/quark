#include <iostream>
#include <fstream>
#include <sstream>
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


//lexer
std::vector<Token> tokenize(const std::string str){
    std::string buf = "";
    std::vector<Token> tokens {};
    for(int i = 0; i < str.length(); i++){
        char c = str.at(i);
        if(std::isalpha(c)){
            while(std::isalnum(str.at(i))){
                buf.push_back(str.at(i));
                i++;
            }
            i--;
            if (buf == "exit"){
                tokens.push_back({.type = TokenType::exit});
                buf = "";
            }else{
                tokens.push_back({.type = TokenType::idn_lit, .value = buf});
                buf = "";
            }
            
        }
        else if(std::isdigit(c)){
            while(std::isdigit(str.at(i))){
                buf.push_back(str.at(i));
                i++;
            }
            i--;
            tokens.push_back({.type = TokenType::int_lit, .value = buf});
            buf = "";
        }
        else if(c == ';'){
            tokens.push_back({.type = TokenType::semi});
            buf = "";
        }
        else if(std::isspace(c)){
            continue;
        }
        else{
            std::cerr << "Error : unknown token " << c << std::endl;
            exit(EXIT_FAILURE);
        }
    }
    return tokens;
}

int main(int argc, char* argv[]){
    if(argc < 2){
        std::cerr << "Error : incorrect usage. try..." << std::endl;
        std::cerr << "quark <input.qr>" << std::endl;
        return EXIT_FAILURE;
    }
    std::cout << "Reading file : " << argv[1] << std::endl;
    //read the file to a string
    std::string contents;
    {
        std::fstream input(argv[1], std::ios::in);
        std::stringstream contentStream; //has the content or smthn idk
        contentStream << input.rdbuf();
        contents = contentStream.str();
    }
    
    std::vector<Token> LexicalTokens = tokenize(contents);
    
    for(Token token : LexicalTokens){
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
            std::cout << std::endl;
            break;
        default:
            break;
        }
    }

    return 0;
}