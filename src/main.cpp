#include <iostream>
#include <fstream>
#include <sstream>
#include "tokenizer.hpp"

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