# Explanation of the process of compilation:
the steps to turn source code into mechine code goes as the following

```mermaid
flowchart TB
    A[Source code] -->|Compiler| B[Assembly]
    B -->|Assembler| C[Object file]
    D[Libraries] --> M(( ))
    C --> M
    M -->|Linker| D[Executable]
```


for the assembler we will use nasm and the linker will be the gnu linker(LD).

## Compiler:
for the compiler we have:

```mermaid
flowchart LR
    A[Source code] --> |Tokenizer| B([Lexical Tokens]) --> |Parser| C([Abstract Syntax Tree]) -->|Generator| D[Executable]
```
