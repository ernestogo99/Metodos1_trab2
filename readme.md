# Métodos Numéricos I — Trabalho 2

## Compilação e execução

Com `g++` e `make` instalados, compile o projeto na raiz do repositório com:

```sh
make
```

Para compilar e executar:

```sh
make run
```

Para remover o executável:

```sh
make clean
```

## Pré-requisitos e Dependências

- **Compilador C++** com suporte ao padrão C++17 (`g++`)
- **Make** para automação da compilação
- Ambiente **Linux**
- Não há dependências de bibliotecas externas (utiliza apenas a biblioteca padrão do C++)

## 1. Sobre o projeto

Este projeto foi desenvolvido para a disciplina de **Métodos Numéricos I**, referente ao **Tema 2** do 2º Trabalho, com o objetivo de implementar e comparar métodos numéricos iterativos para a resolução de sistemas de equações lineares.

O problema consiste em determinar os deslocamentos $d_1, d_2, \dots, d_n$ de um sistema físico a partir da equação matricial:

$$
\boldsymbol{A}\boldsymbol{d} = \boldsymbol{b}
$$

Em vez de resolver o sistema diretamente em uma única etapa, a abordagem proposta calcula inicialmente a matriz inversa $\boldsymbol{A}^{-1}$ coluna por coluna pelos métodos iterativos de **Gauss-Jacobi** e **Gauss-Seidel**, obtendo posteriormente o vetor de deslocamentos por meio de:

$$
\boldsymbol{d} = \boldsymbol{A}^{-1}\boldsymbol{b}
$$

A implementação foi desenvolvida em **C++**, aplicando conceitos de orientação a objetos, modularização, polimorfismo e separação de responsabilidades.

## 2. Problema matemático e restrição física

Dado um sistema linear $\boldsymbol{A}\boldsymbol{d} = \boldsymbol{b}$, onde $\boldsymbol{A} \in \mathbb{R}^{n \times n}$ é a matriz das propriedades do sistema físico, $\boldsymbol{d} \in \mathbb{R}^n$ é o vetor de deslocamentos e $\boldsymbol{b} \in \mathbb{R}^n$ é o vetor dos termos independentes, tem-se:

$$
\boldsymbol{A}\boldsymbol{A}^{-1} = \boldsymbol{I}
$$

Cada coluna $\boldsymbol{x}_j$ da matriz inversa $\boldsymbol{A}^{-1}$ é obtida resolvendo o sistema linear correspondente à $j$-ésima coluna $\boldsymbol{e}_j$ da matriz identidade $\boldsymbol{I}$:

$$
\boldsymbol{A}\boldsymbol{x}_1 = \boldsymbol{e}_1, \quad
\boldsymbol{A}\boldsymbol{x}_2 = \boldsymbol{e}_2, \quad \dots, \quad
\boldsymbol{A}\boldsymbol{x}_n = \boldsymbol{e}_n
$$

De modo que:

$$
\boldsymbol{A}^{-1} = \begin{bmatrix} \boldsymbol{x}_1 & \boldsymbol{x}_2 & \cdots & \boldsymbol{x}_n \end{bmatrix}
$$

### Parâmetros de referência (Calibração — Tema 2)

```math
\boldsymbol{A} = \begin{bmatrix} 5 & 3 & 1 \\ 5 & 6 & 1 \\ 1 & 6 & 7 \end{bmatrix}, \qquad \boldsymbol{b} = \begin{bmatrix} 1 \\ 2 \\ 3 \end{bmatrix}
```

| Parâmetro | Valor |
| :--- | :--- |
| Dimensão ($n$) | $3$ |
| Precisão de teste ($\varepsilon$) | $10^{-6}$ (`0.000001`) |
| Limite físico de segurança | $0{,}4\text{ cm}$ |

**Restrição física:** caso algum deslocamento ultrapasse $0{,}4\text{ cm}$ em módulo ($\lvert d_i \rvert > 0{,}4$), podem ocorrer sérios danos ao sistema físico. Por isso, além da convergência numérica, a aplicação avalia individualmente cada componente $d_i$ em módulo após o cálculo.

## 3. Metodologia

Foram implementados dois métodos iterativos estacionários para resolver cada sistema $\boldsymbol{A}\boldsymbol{x}_j = \boldsymbol{e}_j$.

### 3.1. Método de Gauss-Jacobi

No método de **Gauss-Jacobi**, todas as componentes da nova aproximação $\boldsymbol{x}^{(k+1)}$ são calculadas utilizando exclusivamente os valores da iteração anterior $\boldsymbol{x}^{(k)}$:

$$
x_i^{(k+1)} = \frac{1}{a_{ii}} \left( b_i - \sum_{j < i} a_{ij}x_j^{(k)} - \sum_{j > i} a_{ij}x_j^{(k)} \right)
$$

**Características:**

- Atualiza todas as variáveis simultaneamente ao final de cada iteração.
- Fácil paralelização, porém tende a exigir mais iterações para convergir.
- Requer elementos diagonais não nulos ($a_{ii} \neq 0$).

### 3.2. Método de Gauss-Seidel

No método de **Gauss-Seidel**, os valores recém-calculados na própria iteração $k+1$ são imediatamente reutilizados no cálculo das variáveis seguintes:

$$
x_i^{(k+1)} = \frac{1}{a_{ii}} \left( b_i - \sum_{j < i} a_{ij}x_j^{(k+1)} - \sum_{j > i} a_{ij}x_j^{(k)} \right)
$$

**Características:**

- Utiliza imediatamente as atualizações mais recentes dentro da mesma varredura.
- Em geral converge em significativamente menos iterações do que o método de Gauss-Jacobi.
- Também exige que os elementos da diagonal principal sejam não nulos ($a_{ii} \neq 0$).

## 4. Critério de convergência

Para avaliar a convergência em cada sistema linear resolvido, foram utilizados dois indicadores baseados na norma infinita ($\lVert \cdot \rVert_\infty$):

**Erro absoluto entre aproximações consecutivas:**

$$
E^{(k)} = \left\lVert \boldsymbol{x}^{(k+1)} - \boldsymbol{x}^{(k)} \right\rVert_\infty
$$

**Resíduo do sistema:**

$$
R^{(k)} = \left\lVert \boldsymbol{A}\boldsymbol{x}^{(k+1)} - \boldsymbol{b} \right\rVert_\infty
$$

A convergência é considerada atingida quando o critério de parada definido pela precisão $\varepsilon$ informada pelo usuário é satisfeito, respeitando também um limite máximo de iterações para evitar laços infinitos em sistemas divergentes. Além disso, após montar $\boldsymbol{A}^{-1}$ e calcular $\boldsymbol{d}$, o sistema verifica:

- Resíduo da inversa: $\left\lVert \boldsymbol{A}\boldsymbol{A}^{-1} - \boldsymbol{I} \right\rVert_\infty$
- Resíduo dos deslocamentos: $\left\lVert \boldsymbol{A}\boldsymbol{d} - \boldsymbol{b} \right\rVert_\infty$

## 5. Arquitetura da implementação

O projeto está estruturado de forma modular e orientada a objetos, separando representação matricial, algoritmos numéricos, resultados, serviços de domínio e interface de console.

```text
Metodos1_trab2/
├── include/
│   ├── application/
│   │   └── application.h
│   ├── factory/
│   │   └── factory.h
│   ├── matrices/
│   │   ├── identitymatrix.h
│   │   └── matrix.h
│   ├── methods/
│   │   ├── gaussseidelmethod.h
│   │   ├── jacobimethod.h
│   │   └── linearsystemmethod.h
│   ├── results/
│   │   ├── iterationstep.h
│   │   └── linearsystemresult.h
│   ├── services/
│   │   ├── comparisonservice.h
│   │   ├── displacementservice.h
│   │   └── matrixinverseservice.h
│   └── views/
│       ├── consoleview.h
│       └── simulationinput.h
├── src/
│   ├── application/
│   ├── factory/
│   ├── matrices/
│   ├── methods/
│   ├── services/
│   ├── views/
│   └── main.cpp
├── Makefile
└── README.md
```

### Principais componentes

| Componente | Responsabilidade |
| :--- | :--- |
| `Matrix` | Armazenar matrizes e executar operações matriciais e multiplicação por vetor. |
| `IdentityMatrix` | Gerar matrizes identidade $\boldsymbol{I}_n$ e fornecer colunas $\boldsymbol{e}_j$. |
| `LinearSystemMethod` | Definir a interface abstrata dos métodos iterativos para sistemas lineares. |
| `JacobiMethod` | Implementar o algoritmo iterativo de Gauss-Jacobi. |
| `GaussSeidelMethod` | Implementar o algoritmo iterativo de Gauss-Seidel. |
| `IterationStep` | Armazenar a aproximação, o erro e o resíduo de cada iteração. |
| `LinearSystemResult` | Armazenar a solução final, status de convergência, métricas e histórico completo. |
| `MatrixInverseService` | Calcular $\boldsymbol{A}^{-1}$ resolvendo $\boldsymbol{A}\boldsymbol{x}_j = \boldsymbol{e}_j$ coluna por coluna. |
| `DisplacementService` | Calcular $\boldsymbol{d} = \boldsymbol{A}^{-1}\boldsymbol{b}$ e verificar o limite físico de $0{,}4\text{ cm}$. |
| `ComparisonService` | Consolidar e comparar métricas, matrizes inversas e deslocamentos entre métodos. |
| `Factory` | Centralizar a instanciação dos métodos numéricos. |
| `ConsoleView` | Gerenciar menus, leitura de entradas e formatação das tabelas no terminal. |
| `Application` | Coordenar o fluxo principal da simulação. |

### Princípios utilizados

- **Abstração e Polimorfismo:** `JacobiMethod` e `GaussSeidelMethod` implementam o contrato comum `LinearSystemMethod`, permitindo que `MatrixInverseService` calcule a inversa de forma agnóstica ao método escolhido.
- **Encapsulamento e Separação de Responsabilidades:** cálculos matriciais, serviços de negócio e exibição no terminal são isolados em camadas distintas.

## 6. Resultados obtidos

Os resultados abaixo foram obtidos executando a opção **1 (Testes com valores padrão)** com $\varepsilon = 10^{-6}$ (`0.000001`).

### 6.1. Gauss-Jacobi

Para o sistema de calibração, o método de **Gauss-Jacobi** convergiu nas três colunas da matriz identidade, exigindo **135**, **133** e **120** iterações para as colunas 1, 2 e 3, respectivamente (**388** iterações no total para montar $\boldsymbol{A}^{-1}$).

**Matriz Inversa ($\boldsymbol{A}^{-1}$):**

```math
\boldsymbol{A}^{-1} \approx
\begin{bmatrix}
0{,}35294155 & -0{,}14705844 & -0{,}02941216 \\
-0{,}33333291 & 0{,}33333377 & -0{,}00000044 \\
0{,}23529457 & -0{,}26470542 & 0{,}14705835
\end{bmatrix}
```

**Indicadores:**

| Indicador | Valor |
| :--- | ---: |
| Convergência | Sim |
| Iterações por coluna da inversa (Col. 1 / Col. 2 / Col. 3) | 135 / 133 / 120 (Total: 388) |
| Iterações na resolução direta ($\boldsymbol{A}\boldsymbol{d} = \boldsymbol{b}$) | 150 |
| Resíduo $\lVert \boldsymbol{A}\boldsymbol{A}^{-1} - \boldsymbol{I} \rVert_\infty$ | $6{,}368 \times 10^{-6}$ |
| Resíduo $\lVert \boldsymbol{A}\boldsymbol{d} - \boldsymbol{b} \rVert_\infty$ | $5{,}817 \times 10^{-7}$ |

### 6.2. Gauss-Seidel

Para o mesmo sistema de calibração, o método de **Gauss-Seidel** apresentou convergência substancialmente mais rápida, exigindo **19**, **18** e **4** iterações para as colunas 1, 2 e 3, respectivamente (**41** iterações no total para montar $\boldsymbol{A}^{-1}$).

**Matriz Inversa ($\boldsymbol{A}^{-1}$):**

```math
\boldsymbol{A}^{-1} \approx
\begin{bmatrix}
0{,}35294060 & -0{,}14705825 & -0{,}02941175 \\
-0{,}33333270 & 0{,}33333270 & 0{,}00000000 \\
0{,}23529366 & -0{,}26470542 & 0{,}14705882
\end{bmatrix}
```

**Indicadores:**

| Indicador | Valor |
| :--- | ---: |
| Convergência | Sim |
| Iterações por coluna da inversa (Col. 1 / Col. 2 / Col. 3) | 19 / 18 / 4 (Total: 41) |
| Iterações na resolução direta ($\boldsymbol{A}\boldsymbol{d} = \boldsymbol{b}$) | 6 |
| Resíduo $\lVert \boldsymbol{A}\boldsymbol{A}^{-1} - \boldsymbol{I} \rVert_\infty$ | $1{,}445 \times 10^{-6}$ |
| Resíduo $\lVert \boldsymbol{A}\boldsymbol{d} - \boldsymbol{b} \rVert_\infty$ | $1{,}731 \times 10^{-6}$ |

> **Nota:** A solução analítica exata é:

```math
\boldsymbol{A}^{-1} = \frac{1}{34}\begin{bmatrix} 12 & -5 & -1 \\ -\frac{34}{3} & \frac{34}{3} & 0 \\ 8 & -9 & 5 \end{bmatrix} \approx \begin{bmatrix} 0{,}35294118 & -0{,}14705882 & -0{,}02941176 \\ -0{,}33333333 & 0{,}33333333 & 0{,}00000000 \\ 0{,}23529412 & -0{,}26470588 & 0{,}14705882 \end{bmatrix}
```

### 6.3. Comparação dos deslocamentos e métodos

#### Comparação de esforço iterativo (Inversa vs. Sistema Direto)

Na opção de comparação do sistema (**Etapa 7**), são exibidas as métricas da resolução direta ($\boldsymbol{A}\boldsymbol{d} = \boldsymbol{b}$), enquanto o cálculo da inversa ($\boldsymbol{A}^{-1}$) resolve $n$ sistemas independentes ($\boldsymbol{A}\boldsymbol{x}_j = \boldsymbol{e}_j$):

| Método | Iterações por coluna ($\boldsymbol{A}^{-1}$) | Total de iterações ($\boldsymbol{A}^{-1}$) | Iterações sistema direto ($\boldsymbol{A}\boldsymbol{d} = \boldsymbol{b}$) |
| :--- | :---: | :---: | :---: |
| **Gauss-Jacobi** | 135 / 133 / 120 | 388 | 150 |
| **Gauss-Seidel** | 19 / 18 / 4 | 41 | 6 |

#### Comparação dos deslocamentos ($\boldsymbol{d} = \boldsymbol{A}^{-1}\boldsymbol{b}$)

| Deslocamento | Gauss-Jacobi (cm) | Gauss-Seidel (cm) | Módulo $\lvert d_i \rvert$ (cm) | Limite (cm) | Status |
| :--- | :---: | :---: | :---: | :---: | :---: |
| $d_1$ | $-0{,}02941180$ | $-0{,}02941113$ | $\approx 0{,}029411$ | $0{,}4$ | SEGURO |
| $d_2$ | $0{,}33333329$ | $0{,}33333270$ | $\approx 0{,}333333$ | $0{,}4$ | SEGURO |
| $d_3$ | $0{,}14705878$ | $0{,}14705928$ | $\approx 0{,}147059$ | $0{,}4$ | SEGURO |

### 6.4. Análise do movimento físico

Para o sistema de referência do Tema 2, a solução exata dos deslocamentos é:

```math
\boldsymbol{d} = \begin{bmatrix} -1/34 \\ 1/3 \\ 5/34 \end{bmatrix} \approx \begin{bmatrix} -0{,}02941176 \\ 0{,}33333333 \\ 0{,}14705882 \end{bmatrix}\text{ cm}
```

Como todos os deslocamentos em módulo ($\lvert d_1 \rvert \approx 0{,}0294\text{ cm}$, $\lvert d_2 \rvert \approx 0{,}3333\text{ cm}$ e $\lvert d_3 \rvert \approx 0{,}1471\text{ cm}$) permanecem abaixo do limite crítico de $0{,}4\text{ cm}$, **o sistema físico opera em condição segura**, sem risco de danos estruturais nesse cenário.

## 7. Funcionalidades da aplicação

A aplicação permite:

- Executar testes pré-configurados com a matriz $\boldsymbol{A}$ e o vetor $\boldsymbol{b}$ de calibração do Tema 2.
- Inserir matrizes $\boldsymbol{A}_{n \times n}$, vetores $\boldsymbol{b}_{n \times 1}$ e precisões $\varepsilon$ personalizadas.
- Executar individualmente os métodos de **Gauss-Jacobi** e **Gauss-Seidel**.
- Comparar lado a lado as matrizes inversas, deslocamentos, erros e resíduos obtidos por ambos os métodos.
- Visualizar o histórico detalhado de aproximações, erros e resíduos por iteração para cada coluna de $\boldsymbol{A}^{-1}$.
- Identificar casos de não convergência e emitir alertas automáticos quando algum deslocamento ultrapassa o limite físico de segurança ($0{,}4\text{ cm}$).

## 8. Tecnologias utilizadas

- **C++** — implementação dos algoritmos numéricos, serviços e interface de console.
- **Biblioteca Padrão do C++** — manipulação de vetores, entradas/saídas e precisão numérica.
- **Makefile** — automação do processo de compilação e limpeza do projeto.

## 9. Conclusão

A implementação permitiu aplicar e comparar os métodos iterativos de **Gauss-Jacobi** e **Gauss-Seidel** na inversão de matrizes e na resolução de sistemas lineares aplicados a um problema físico de deslocamentos.

Os resultados experimentais confirmaram que ambos os métodos convergem para a mesma matriz inversa $\boldsymbol{A}^{-1}$ e para o mesmo vetor de deslocamentos $\boldsymbol{d}$ dentro da precisão especificada ($\varepsilon = 10^{-6}$). Contudo, o método de **Gauss-Seidel** mostrou-se expressivamente mais eficiente em número de iterações (41 iterações totais contra 388 do Gauss-Jacobi para o cálculo de $\boldsymbol{A}^{-1}$, e 6 contra 150 na resolução direta), evidenciando o ganho obtido ao reutilizar imediatamente as estimativas atualizadas durante cada iteração.

Por fim, a verificação do limite físico de $0{,}4\text{ cm}$ demonstrou que, para o sistema de calibração proposto, nenhum componente ultrapassa o limiar crítico, garantindo a integridade física do sistema.

---

**Projeto acadêmico — Métodos Numéricos I**  
**Linguagem:** C++