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