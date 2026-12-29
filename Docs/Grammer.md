# The Grammer of the Abstract Syntax Tree (AST)

$$
\begin{align}
[\text{prog}] &\to [\text{stmt}]^* \\
[\text{stmt}] &\to 
\begin{cases}
exit(\text{[expr]});\\
let\space\text{idnt} = [\text{expr}];\\
const\space\text{idnt} = [\text{literal}];
\end{cases}\\
[\text{Expr}] &\to 
\begin{cases}
    [\text{Term}]\\
    [\text{BinExpr}]
\end{cases}\\
[\text{BinExpr}] &\to
\begin{cases}
    [\text{Expr}]*[\text{Expr}] &prec = 1\\
    [\text{Expr}]/[\text{Expr}] &prec = 1\\
    [\text{Expr}]+[\text{Expr}] &prec = 0\\
    [\text{Expr}]-[\text{Expr}] &prec = 0\\
\end{cases}\\

[\text{Term}] &\to 

\begin{cases}
    [\text{Literal}] \\
    \text{idnt}\\
    ([\text{Expr}])\\
\end{cases}\\

[\text{Literal}] &\to 
\begin{cases}
    \text{int\_lit} \\
\end{cases}\\

\end{align} 


$$

#### Note:
```
[name]  describes a node
[name]* node repeated 0 or more times
->      connected to

```