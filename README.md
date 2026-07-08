*This project has been created as part of the 42 curriculum by eguedes-, ecallisa.*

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

## Instruções

O projeto foi escrito em C. Para compilar, utilize o utilitário `make` na raiz do repositorio.  
O programa deve ser chamado a partir do terminal com flags para escolher a o algoritmo de ordenação, sendo eles:  
--simple - será forçado o uso do "selection sort adaptado"  
--medium - será forçado o uso do "chunk based sort"  
--complex - será forçado o uso do "quicksort adaptado"  
--adaptive - é a escolha padrão caso não seja selecionada nenhuma flag.   
--bench - pode ser usado com qualquer outra flag e imprime no terminal quantas vezes cada operação foi realizada.  
Calcula qual é a desordem incial e escolhe um algoritmo pre-determinado.  
Caso seja escolhida mais de uma flag, será considerada apenas a ultima escolhida.  
Antes de qualquer operação será calculada a desordem inicial, melhor descrita na seção "Algoritmo Adaptive".  
Também será determinado um index para cada numero, com base em qual seria a sua posição ideal em ordem cresente. Este index será utilizado para identificar o quão próximo ou distante o numéro está de sua posição final.  
Caso seja fornecido numeros repetidos ou qualquer informação diferente de numero inteiro, o programa será encerrado com mensagem de "Error".  

### Algoritmos Selecionados:

1. **Selection sort daptado**  
Este algoritmo é O(n²), o objetivo inicial é selecionar o menor elemento dentro da stack A, após encontrado levar ele para o topo
e fazer um push para stack B.  
Depois repetimos o mesmo processo de selecionar o menor elementor e levar para stack B até que a stack A esteja vazia.  
Depois que a stack A esteja vazia veremos que a stack B estara ordenada na ordem decrescente, então é só fazer varios push até que a stack B esteja vazia e assim teremos a stack A com todos com os números ordenados na ordem crescente

2. **Chunk based sort**  
Este algoritmo é O(n√n), a ideia é pegar o número de elementos dentro da stack A e fazer a raiz quadrada desse número dando resultado no número de chunks que teremos, os chunks são grupos de números onde teremos limitadores em cada, pois um chunk só aceita números se estiver no intervalo permitido dentro do chunk.
Ex: temos n elementos na stack A, então teremos √n chunks e cada chunk tera n/√n elementos, por exemplo, se tivermos a stack A com os números 1 2 3 4, então teremos 2 chunks e cada chunk tem 2 elementos então o primeiro chunk aceita os número de 1 a 2 e segundo chunk aceita os números de 3 a 4.
A primeira tarefa do algoritmo será pegar o menor chunk possivel e levar o chunk inteiro na stack B, depois pegar o segundo menor chunk possível e levar ele para a stack B, repetindo esse processo até que a stack A esteja vazia.  
Agora teremos a stack B ordenada em chunks na ordem decrescente, o primeiro chunk será aquele que tem os maiores numeros possiveis, o segundo chunk será o segundo maior e assim por diante. Como os números não estão ordenados dentro dos chunks então executamos um algoritmo O(n²) para cada chunk, ele basicamente vai selecionar o maior número dentro da stack B e buscará menor caminho possivel para chegar no topo e dar um push para a stack A, e o algoritmos irá repetir até que a stack B esteja vazia. Perceba que como  os números já estão pré-ordenados em chunks dentro da stack B então é só buscar o maior elemento dentro da stack B que automaticamente o os chunks serão retirados em ordem decrescente.  
Depois de todo esse processo teremos a stack A ordenada em ordem crescente.

3. **Quicksort adaptado**  
Este algoritmo é O(nlogn), para conseguir chegar nessa complexidade usamos recursão. Este algoritmos possui duas funções recursivas, podemos chama-las de quicksort_a e quicksort_b, elas funcionam de forma parecida mas com algumas diferenças. O primeiro passo deste algoritmos é chamar quicksort_a, ele irá dividir a stack_A pela metade usando como criterio o "pivô", ele é escolhido de acordo com a mediana dos números dentro da stack A, então números que forem menor que pivô são levados para a stack B e números maiores ou iguais que o pivô ficam no fundo da stack A, este processo é repetido até que a stack A chegue nó caso base de 3 números na stack A que irá ser ordenado usando apenas rotações sejam reversas ou não e swap com o objetivo de ordenar em ordem crescente, e após isso é chamado a função quicksort_b, mas antes entrar nela veja que como estamos usando recursão, perceba que dividimos a stack A diversas vezes e em cada divisão sempre leva a metade para a stack B, e cada bloco de números levado para stack B será executado o quicksort_B, a questão é saber qual bloco vai chamar o quicksort_b primeiro? O primeiro bloco que vai chamar o quicksort_b será o ultimo bloco levado para stack_b pelo quicksort_a  
A função quicskort_b irá pegar esse ultimo bloco recebido pelo quicksort_a, e então ele irá pegar o pivô dentro desse bloco de números, perceba que o quicksort_b não pode olhar para os números fora de seu bloco, e ele irá levar números que são maiores ou iguais que o pivô para a stack A, perceba que é diferente do quicksort_a, e números menores que o pivo ficam, apos essa divisão de números e levar a metade maior desse bloco é chamado a função quicksort_a para esse bloco que foi levado para a stack A e só depois é chamado e chamado o quicksort_b, então pode-se dizer que só voltamos a trabalhar no bloco que era a metade menor que ficou só após que o quicksort_a termine, perceba que a quicksort_a tambem irá chamar quicksort_b mas não pensemos nisso por enquanto, e que denovo será dividido levando a metade para maior para a stack A e a metade menor fica e apos isso é chamada quicksort_a e depois quicksort_b, este processo irá repetir até que chegue no caso base onde só haverá 3 numeros no bloco, não estamos falando da stack B inteira, esse caso base irá usar operações como rotações sejam reversas ou não e swap, com o objetivo de levar o maior numero primeiro para stack A até que o bloco fique vazio  
Depois de todas essas recusões teremos a stack A com todos os números ordenados em ordem crescente.

4. **Adaptive**  
Este algoritmo calcula a desordem inicial com a fórmula abaixo e esolhe qual algoritmo de ordenação utilizar.
Se a desordem for maior ou igual a 0.5 será escolhido o algoritmo "Quicksort Adaptado", caso seja menor que 0.5 e superior ou igual a 0.2, será escolhido o algoritmo "Chunk Based Sort", e em último caso se a pilha já estiver quase ordenada com desordem inferior a 0.2 será usado o algoritmo "Selection Sort Adaptado".
function compute_disorder(stack a):
   mistakes = 0
   total_pairs = 0
   for i from 0 to size(a)-1:
      for j from i+1 to size(a)-1:
         total_pairs += 1
         if a[i] > a[j]:
            mistakes += 1
   return mistakes / total_pairs

## Fontes

Utilizamos site de pesquisa Google, repositórios no Github, respostas de IA Gemini, Copilot, Claude e ChatGPT como principais fontes de informação.
O uso da IA nos ajudou muito a estruturar o projeto para torna-lo bem modular, de modo que em regra cada função tenha uma única finalidade.
Também foi utilizado IA para identificar vazamentos de memória com mais facilidade, tanto em casos de erro quanto em encerramento correto do programa.
Os algoritmos de ordenação foram baseados no livro Introduction to algorithms 4ed do autor Cormen.

## Contribuição pessoal

*eguedes-* foi o responsável principalmente pela organização do projeto para que recebesse a estrutura opcional do benchmarket. Criou as funções básicas de rotação e troca de números e a função dispatcher.
*ecallisa* foi o responsável pela criação dos algoritmos de ordenação, principalmente quanto da partição do "Chunk Based Sort" e da recursão no "Quicksort Adaptado", que exigiu muito conhecimento técnico para a execução correta da ordenação. Também realizou a finalização do algoritmo do benchmarket com a criação do arquivo mini_printf.c e da função bench.
Por descuido na estrutura inicial do projeto, tivemos muito vazamento de memória que foi tratado por ambos durante a etapa final.