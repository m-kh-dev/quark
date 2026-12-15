# The Grammer of the Abstract Syntax Tree (AST)

$$
\begin{align}
[\text{prog}] &\to [\text{stmt}]^* \\
[\text{stmt}] &\to 
\begin{cases}
exit(\text{[expr]});\\
let\space\text{idnt} = [\text{expr}];
\end{cases}\\
[\text{expr}] &\to \text{int\_lit} \\

\end{align} 
$$

#### Note:
```
[name]  describes a node
[name]* node repeated 0 or more times
->      connected to

```