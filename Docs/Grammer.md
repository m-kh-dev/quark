# The Grammer of the Abstract Syntax Tree (AST)

$$
\begin{align}
[\text{prog}] &\to [\text{stmt}]^* \\
[\text{stmt}] &\to 
\begin{cases}
exit(\text{[expr]});\\
let\space\text{idnt} = [\text{expr}];
\end{cases}\\
[\text{expr}] &\to 
\begin{cases}
    \text{int\_lit} \\
    \text{idnt}\\
    [\text{BinExpr}]
\end{cases}\\
[\text{BinExpr}] &\to
\begin{cases}
    [\text{Expr}]*[\text{Expr}] &prec = 1\\
    [\text{Expr}]+[\text{Expr}] &prec = 0
\end{cases}\\

[\text{Term}] &\to 

\begin{cases}
    \text{int\_lit} \\
    \text{idnt}\\
\end{cases}\\

\end{align} 


$$

#### Note:
```
[name]  describes a node
[name]* node repeated 0 or more times
->      connected to

```