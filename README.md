*This project has been created as part of the 42 curriculum by eguedes-.*

# Push_swap

## Descrição
O **Push_swap** é um projeto de rigor algorítmico focado em ordenação de dados.
O objetivo principal é ordenar um conjunto de números inteiros em uma pilha
(Pilha A), utilizando uma pilha auxiliar (Pilha B) e um conjunto restrito de 
operações (rotações, trocas e transferências). 

O desafio central não é apenas ordenar os números, mas fazê-lo com o 
**menor número possível de movimentos**, exigindo a escolha e adaptação 
minuciosa de algoritmos de ordenação baseados no tamanho do conjunto de dados
de entrada.

## Algoritmos e Escolhas Técnicas

Para garantir um código escalável, limpo e dentro das normas da escola
(Norminette), o projeto foi desenhado utilizando uma
**Arquitetura de Despachante (Dispatcher)**. 
As funções de manipulação de memória são completamente isoladas de operações
de I/O (como `write`). Um despachante central utiliza uma Tabela de Pesquisa
Estática (*Static Lookup Table*) com ponteiros de função para rotear comandos,
permitindo fácil integração de modos de teste (como flags `--bench`) e 
evitando código repetitivo.

### Algoritmos Selecionados:

1. **Simple Sort (Para 3 números):**
   * **Justificativa:** Algoritmos complexos são ineficientes para conjuntos
   minúsculos. O algoritmo base para 3 números identifica matematicamente a
   posição do maior nó e utiliza, no máximo, dois movimentos na Pilha A
   (`sa`, `ra`, ou `rra`) para garantir a ordenação perfeita sem utilizar
   a Pilha B.
   
2. **Radix Sort (Baseado em Bits - Para 100+ números):**
   * **Justificativa:** Em vez de utilizar algoritmos de custo de movimento
   dinâmico (que exigem muitos cálculos e repetições de varredura na memória),
   optei pelo Radix Sort operando em base binária (Bitwise).
   * **Explicação:** Antes da ordenação, os valores reais recebem um "índice"
   (de 0 a N-1). O algoritmo avalia bit a bit esse índice.
   Se o bit atual for `0`, o nó é transferido para a Pilha B (`pb`).
   Se for `1`, ele é rotacionado na Pilha A (`ra`).
   Após cada nível de profundidade de bit, a Pilha B retorna os nós
   para a A (`pa`).
   É uma abordagem que garante complexidade previsível $O(d * (n+b))$,
   resultando numa performance determinística e eficiente para listas
   maiores através de aritmética de ponteiros.

## Instruções

### Compilação
O projeto foi escrito em C. Para compilar, utilize o utilitário `make` na
raiz do repositório:
```bash
make
