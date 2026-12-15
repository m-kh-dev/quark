#include <fstream>
#include <sstream>

#include "tokenizer.hpp"
#include "parser.hpp"
#include "generation.hpp"

int main(int argc, char* argv[]){
    if(argc < 2){
        std::cerr << "Error : incorrect usage. try..." << std::endl;
        std::cerr << "quark <input.qr>" << std::endl;
        return EXIT_FAILURE;
    }
    //std::cout << "Reading file : " << argv[1] << std::endl;
    //read the file to a string
    std::string contents;
    {
        std::fstream input(argv[1], std::ios::in);
        std::stringstream contentStream; //has the content or smthn idk
        contentStream << input.rdbuf();
        contents = contentStream.str();
    }
    
    Tokenizer tokenizer(std::move(contents));
    std::vector<Token> LexicalTokens = tokenizer.tokenize();

    /*
    for(Token token : LexicalTokens){
        printToken(token);
    }
    */
    Parser parser(std::move(LexicalTokens));
    std::optional<NodeExit> tree = parser.parse();
    if(!tree.has_value()){
        std::cerr << "Error : parsing failed." << std::endl;
        return EXIT_FAILURE;
    }
    Generator generator(tree.value());
    {
        std::fstream file("out.asm", std::ios::out);
        file << generator.generate();
    }

    system("nasm -felf64 out.asm -o out.o");
    system("ld -o out out.o");
    return 0;
}