# Busca Heurística: Mapa da Romênia 🗺️🤖

Este repositório contém a implementação de algoritmos de busca heurística em grafos, desenvolvida como parte da atividade da disciplina de Inteligência Artificial (ECOI22).

O projeto resolve o clássico problema de otimização de rotas rodoviárias no mapa da Romênia, proposto por Russell e Norvig (2021) no livro *Artificial Intelligence: A Modern Approach*.

## 🚀 Sobre o Projeto

O objetivo principal é encontrar o melhor caminho de uma cidade de origem (ex: Arad) até uma cidade de destino (ex: Bucharest) implementando e comparando dois algoritmos clássicos de Inteligência Artificial:

1.  **Busca Gulosa (Greedy Best-First Search) - [Concluído]**
    *   Toma decisões baseadas exclusivamente na estimativa de distância até o objetivo.
    *   Fórmula: $f(n) = h(n)$
2.  **Busca A\* (A Estrela) - [Concluído]**
    *   Avalia tanto o custo real acumulado do caminho percorrido quanto a estimativa até o destino, garantindo a rota ótima.
    *   Fórmula: $f(n) = g(n) + h(n)$

## 🛠️ Tecnologias e Bibliotecas Utilizadas

Este projeto foi desenvolvido em **C++ puro**, construindo as estruturas de dados (grafos e listas encadeadas) do zero com ponteiros, sem o uso de bibliotecas de alto nível da STL (como `<vector>`, `<queue>` ou `<string>`), garantindo total controle de memória e eficiência.

As bibliotecas padrão utilizadas na implementação foram:
* `<iostream>`: Para operações básicas de entrada e saída no console.
* `<climits>`: Fundamental para a precisão do Algoritmo A*. Utilizamos a constante `INT_MAX` para representar o conceito de "infinito" ($\infty$) exigido pela teoria dos grafos. Ela inicializa os arrays de custo de caminho ($g(n)$ e $f(n)$), garantindo que a primeira rota válida descoberta pelo algoritmo atualize os valores corretamente e registre o menor caminho possível.

*   **Estrutura do Grafo:** Implementado através de um array estático de structs `Cidade`, onde cada cidade possui um ponteiro para uma **lista encadeada simples** (`Vizinho`) representando suas arestas.
*   **Mapeamento Otimizado:** Uso de `enum` associado a arrays constantes para indexação em tempo $O(1)$, prevenindo uso excessivo de memória e processamento de strings.
*   **Dados:**
    *   $g(n)$: Distância real entre as cidades (custo da aresta).
    *   $h(n)$: Heurística de distância em linha reta até a cidade de Bucharest.

## 💻 Como Compilar e Executar

Certifique-se de ter um compilador C++ instalado em sua máquina (como o `g++` ou `clang`).

1. Clone este repositório:
```bash
git clone [https://github.com/WilsonJr001/Busca_Heuristica.git](https://github.com/WilsonJr001/Busca_Heuristica.git)
