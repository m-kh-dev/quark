# Quark programming language:

this project is a compiler for a simple programming language


# Explanation of the process of compilation
the steps to turn source code into mechine code goes as the following


source code   --compiler-->  assembly   --assembler-->   object file  (+Libs)  --Linker-->   mechine code


for the assembler we will use nasm and the linker will be the gnu linker(LD).


Compiler:

source code --Lexer--> Lexical tokens --parser--> Abstract Syntax Tree  --Generator-->  Assembly