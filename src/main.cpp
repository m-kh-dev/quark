#include <fstream>
#include <sstream>
#include <filesystem>
#include <iostream>

#include "tokenizer.hpp"
#include "parser.hpp"
#include "generation.hpp"

namespace fs = std::filesystem;

std::unordered_map<std::string, std::string> helpMessages = {
    {"--help","displays this information"},
    {"-h", "does the same thing as --help"},
    {"-o", "-o <output_file> : specify the full path (including directory) for the compiled executable."},
    {"-debug", "-debug : enable debug mode for verbose output."},
};

void compile(const std::string& contents, const fs::path& outputPath){
    //tokenize the string
    Tokenizer tokenizer(std::move(contents));
    std::vector<Token> LexicalTokens = tokenizer.tokenize();

    //parse the tokens into an AST
    Parser parser(std::move(LexicalTokens));
    std::optional<NodeProg> tree = parser.parse();
    if(!tree.has_value()){
        std::cerr << "Error : parsing failed." << std::endl;
        exit(EXIT_FAILURE);
    }

    //generate assembly code from the AST
    Generator generator(tree.value());

    fs::path outputDir = outputPath.parent_path();
    if(outputDir.empty()){
        outputDir = ".";
    }

    fs::path asmPath = outputDir / "out.asm";
    fs::path objPath = outputDir / "out.o";
    fs::path exePath = outputPath;

    {
        std::fstream file(asmPath, std::ios::out);
        if(!file.is_open()){
            std::cerr << "Error : could not open " << asmPath << " for writing." << std::endl;
            exit(EXIT_FAILURE);
        }
        file << generator.generate();
    }

    //compile and link the assembly code into an executable
    std::string nasmCmd = "nasm -felf64 \"" + asmPath.string() + "\" -o \"" + objPath.string() + "\"";
    if(system(nasmCmd.c_str()) != 0){
        std::cerr << "Error : nasm failed." << std::endl;
        exit(EXIT_FAILURE);
    }

    std::string ldCmd = "ld -o \"" + exePath.string() + "\" \"" + objPath.string() + "\"";
    if(system(ldCmd.c_str()) != 0){
        std::cerr << "Error : ld failed." << std::endl;
        exit(EXIT_FAILURE);
    }
}

void parseArguments(int argc, char* argv[], fs::path& inputPath, fs::path& outputPath, bool& debugMode){
    if(argc < 2){
        std::cerr << "Error : incorrect usage." << std::endl;
        std::cerr << "Usage: quark <input.qr> [-o <output_file>]" << std::endl;
        exit(EXIT_FAILURE);
    }
    
    if(std::string(argv[1]) == "-h" || std::string(argv[1]) == "--help"){
        if(argc > 2){
            std::string helpArg = argv[2];
            if(helpMessages.find(helpArg) != helpMessages.end()){
                std::cout << helpMessages[helpArg] << std::endl;
                exit(EXIT_SUCCESS);
            }
            else{
                std::cerr << "Error : unknown help option: " << helpArg << std::endl;
                exit(EXIT_FAILURE);
            }
        }
        std::cout << "Usage: quark <input.qr> [options]" << std::endl;
        std::cout << "Options:" << std::endl;
        for(const auto& [option, message] : helpMessages){
            std::cout << "  " << message << std::endl;
        }
        
        exit(EXIT_SUCCESS);
    }

    inputPath = argv[1];

    // Verify input exists
    if(!fs::exists(inputPath)){
        std::cerr << "Error : input file does not exist: " << inputPath << std::endl;
        exit(EXIT_FAILURE);
    }

    // Default output path: input directory / "out"
    outputPath = inputPath.parent_path() / "out";
    if(outputPath.parent_path().empty()){
        outputPath = "./out";
    }

    //compiler options
    for(int i = 2; i < argc; ++i){
        std::string arg = argv[i];
        if(arg == "-o" && i + 1 < argc){
            outputPath = argv[i + 1];
            ++i; // skip next argument
        }
        else if(arg == "-debug"){
            debugMode = true;
        }
        else{
            std::cerr << "Error : unknown option: " << arg << std::endl;
            exit(EXIT_FAILURE);
        }
    }

    // Ensure output directory exists
    fs::path outDir = outputPath.parent_path();
    if(!outDir.empty() && !fs::exists(outDir)){
        std::cerr << "Error : output directory does not exist: " << outDir << std::endl;
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char* argv[]){
    fs::path inputPath;
    fs::path outputPath;
    bool debugMode = false;
    parseArguments(argc, argv, inputPath, outputPath, debugMode);

    //read the file to a string
    std::string contents;
    {
        std::fstream input(inputPath, std::ios::in);
        if(!input.is_open()){
            std::cerr << "Error : could not open input file: " << inputPath << std::endl;
            return EXIT_FAILURE;
        }
        std::stringstream contentStream;
        contentStream << input.rdbuf();
        contents = contentStream.str();
    }

    compile(contents, outputPath);

    return 0;
}