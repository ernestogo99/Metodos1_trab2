# Métodos Numéricos 1 — Cálculo de Matriz Inversa e Deslocamentos

## 1. Sobre o projeto

Este projeto tem como objetivo desenvolver um sistema em C++ para calcular a matriz inversa de uma matriz quadrada e determinar os deslocamentos de um sistema físico por meio dos métodos iterativos de **Gauss-Jacobi** e **Gauss-Seidel**.

O problema é representado pelo sistema linear:

$$
\begin{aligned}
\boldsymbol{A}\boldsymbol{d} &= \boldsymbol{b}
\end{aligned}
$$

Onde:

- **A:** matriz das propriedades do sistema físico;
- **d:** vetor das incógnitas, representando os deslocamentos;
- **b:** vetor dos termos independentes;
- **ε:** precisão desejada para os cálculos.

O sistema deverá calcular a matriz inversa **A⁻¹** e, posteriormente, determinar o vetor de deslocamentos:

$$
\begin{aligned}
\boldsymbol{d} &= \boldsymbol{A}^{-1}\boldsymbol{b}
\end{aligned}
$$

### 1.1. Limite físico de segurança

O enunciado estabelece que deslocamentos superiores a 0,4 cm em módulo podem provocar danos ao sistema.

Portanto, após calcular os deslocamentos, o programa deverá analisar cada componente do vetor:

$$
\begin{aligned}
|d_i| &> 0{,}4
\end{aligned}
$$

Caso essa condição seja satisfeita, o deslocamento deverá ser identificado como crítico.

---

## 2. Objetivos do projeto

- Implementar o método de **Gauss-Jacobi** para resolver sistemas lineares.
- Implementar o método de **Gauss-Seidel** para resolver sistemas lineares.
- Calcular a matriz inversa utilizando os dois métodos iterativos.
- Determinar o vetor de deslocamentos por meio de **d = A⁻¹b**.
- Comparar os resultados obtidos pelos métodos.
- Analisar os erros, resíduos e quantidades de iterações.
- Identificar deslocamentos que ultrapassem o limite físico de segurança.
- Permitir a entrada de diferentes matrizes, vetores e precisões.

---

## 2.2 Como rodar

Execute o comando na raiz do projeto

```
make run
```

para limpar os resíduos execute:

```
make clean
```

## 3. Fundamentação matemática

### 3.1. Sistema de equações lineares

O problema parte da representação matricial:

$$
\begin{aligned}
\boldsymbol{A}\boldsymbol{d} &= \boldsymbol{b}
\end{aligned}
$$

Para determinar os deslocamentos, utilizaremos a matriz inversa:

$$
\begin{aligned}
\boldsymbol{d} &= \boldsymbol{A}^{-1}\boldsymbol{b}
\end{aligned}
$$

### 3.2. Cálculo da matriz inversa

Sabemos que:

$$
\begin{aligned}
\boldsymbol{A}\boldsymbol{A}^{-1} &= \boldsymbol{I}
\end{aligned}
$$

Onde **I** representa a matriz identidade.

A matriz inversa será calculada coluna por coluna, resolvendo os seguintes sistemas:

$$
\begin{aligned}
\boldsymbol{A}\boldsymbol{x}_1 &= \boldsymbol{e}_1, &
\boldsymbol{A}\boldsymbol{x}_2 &= \boldsymbol{e}_2, &
\ldots, &
\boldsymbol{A}\boldsymbol{x}_n &= \boldsymbol{e}_n
\end{aligned}
$$

Onde **eᵢ** representa a i-ésima coluna da matriz identidade.

Cada solução encontrada corresponderá a uma coluna da matriz inversa:

$$
\begin{aligned}
\boldsymbol{A}^{-1}
&=
\begin{bmatrix}
\boldsymbol{x}_1 & \boldsymbol{x}_2 & \cdots & \boldsymbol{x}_n
\end{bmatrix}
\end{aligned}
$$

Esse procedimento será realizado separadamente pelos métodos de Gauss-Jacobi e Gauss-Seidel.

### 3.3. Método de Gauss-Jacobi

O método de **Gauss-Jacobi** calcula cada variável utilizando exclusivamente os valores da iteração anterior.

$$
\begin{aligned}
x_i^{(k+1)}
&= \frac{1}{a_{ii}}
\left(
b_i
-\sum_{j<i}a_{ij}x_j^{(k)}
-\sum_{j>i}a_{ij}x_j^{(k)}
\right)
\end{aligned}
$$

Em que xᵢ⁽ᵏ⁾ é o valor da variável i na iteração k.

### 3.4. Método de Gauss-Seidel

O método de **Gauss-Seidel** utiliza imediatamente os valores atualizados durante a própria iteração.

$$
\begin{aligned}
x_i^{(k+1)}
&= \frac{1}{a_{ii}}
\left(
b_i
-\sum_{j<i}a_{ij}x_j^{(k+1)}
-\sum_{j>i}a_{ij}x_j^{(k)}
\right)
\end{aligned}
$$

Em que os valores com índice j < i já foram atualizados na iteração k + 1.

### 3.5. Critérios de convergência

O programa utilizará critérios de parada baseados no erro entre aproximações consecutivas e no resíduo do sistema.

Erro:

$$
\begin{aligned}
E^{(k)}
&= \left\|\boldsymbol{x}^{(k+1)}-\boldsymbol{x}^{(k)}\right\|_\infty
\end{aligned}
$$

Resíduo:

$$
\begin{aligned}
R^{(k)}
&= \left\|\boldsymbol{A}\boldsymbol{x}^{(k+1)}-\boldsymbol{b}\right\|_\infty
\end{aligned}
$$

A convergência será considerada atingida quando:

$$
\begin{aligned}
E^{(k)} &< \varepsilon
\qquad\text{e}\qquad
R^{(k)} &< \varepsilon
\end{aligned}
$$

Também será estabelecido um limite máximo de iterações para evitar execuções indefinidas.

---

## 4. Dados de referência para calibração

O sistema deverá ser calibrado utilizando a matriz e o vetor fornecidos no enunciado.

### Matriz A

$$
\begin{aligned}
\boldsymbol{A}
&=
\begin{bmatrix}
5 & 3 & 1\\
5 & 6 & 1\\
1 & 6 & 7
\end{bmatrix}
\end{aligned}
$$

### Vetor b

$$
\begin{aligned}
\boldsymbol{b}
&=
\begin{bmatrix}
1\\
2\\
3
\end{bmatrix}
\end{aligned}
$$

### Precisão

A precisão será informada pelo usuário durante a execução.

## 5. Estrutura de pastas

O projeto seguirá uma organização orientada a objetos, separando as responsabilidades em diretórios específicos.

```text
metodos-numericos-2/
├── include/
│   ├── matrices/
│   │   ├── matrix.h
│   │   └── identitymatrix.h
│   ├── methods/
│   │   ├── linearsystemmethod.h
│   │   ├── jacobimethod.h
│   │   └── gaussseidelmethod.h
│   ├── results/
│   │   ├── iterationstep.h
│   │   └── linearsystemresult.h
│   ├── services/
│   │   ├── matrixinverseservice.h
│   │   ├── displacementservice.h
│   │   └── comparisonservice.h
│   ├── views/
│   │   ├── consoleview.h
│   │   └── simulationinput.h
│   ├── application/
│   │   └── application.h
│   └── factory/
│       └── factory.h
├── src/
│   ├── matrices/
│   ├── methods/
│   ├── services/
│   ├── views/
│   ├── application/
│   ├── factory/
│   └── main.cpp
├── Makefile
└── README.md
```

### 5.1. Responsabilidades das classes

| Classe                 | Responsabilidade                                         |
| ---------------------- | -------------------------------------------------------- |
| `Matrix`               | Armazenar e manipular matrizes.                          |
| `IdentityMatrix`       | Construir matrizes identidade.                           |
| `LinearSystemMethod`   | Definir o contrato dos métodos iterativos.               |
| `JacobiMethod`         | Implementar Gauss-Jacobi.                                |
| `GaussSeidelMethod`    | Implementar Gauss-Seidel.                                |
| `IterationStep`        | Armazenar informações de cada iteração.                  |
| `LinearSystemResult`   | Armazenar solução, erro, resíduo e histórico.            |
| `MatrixInverseService` | Calcular a matriz inversa coluna por coluna.             |
| `DisplacementService`  | Calcular e analisar os deslocamentos.                    |
| `ComparisonService`    | Comparar os métodos e seus resultados.                   |
| `Factory`              | Instanciar os métodos numéricos.                         |
| `ConsoleView`          | Gerenciar entradas, menus e apresentação dos resultados. |
| `Application`          | Coordenar o funcionamento do sistema.                    |

---

## Etapas de desenvolvimento

O desenvolvimento será dividido em etapas para facilitar a implementação, os testes e a validação matemática.

### Etapa 1 — Estrutura de matrizes

Implementar a classe `Matrix`, responsável pelo armazenamento e pelas operações básicas com matrizes.

Funcionalidades previstas:

- Criar matrizes de dimensões definidas.
- Acessar e modificar elementos.
- Consultar quantidade de linhas e colunas.
- Validar dimensões.
- Implementar operações necessárias para os cálculos.
- Implementar multiplicação de matrizes e multiplicação por vetores.

Também será criada a classe `IdentityMatrix`.

### Etapa 2 — Estrutura de resultados e histórico

Criar as estruturas responsáveis por armazenar os resultados dos métodos.

Informações previstas:

- Solução aproximada.
- Erro por iteração.
- Resíduo do sistema.
- Quantidade de iterações.
- Estado da convergência.
- Histórico completo das iterações.

### Etapa 3 — Implementação de Gauss-Jacobi

Implementar o algoritmo de Gauss-Jacobi.

O método deverá:

- Receber a matriz A e o vetor b.
- Receber a precisão desejada.
- Receber uma aproximação inicial.
- Executar as iterações.
- Calcular erro e resíduo.
- Identificar convergência ou falha.

### Etapa 4 — Implementação de Gauss-Seidel

Implementar o algoritmo de Gauss-Seidel seguindo a mesma estrutura de resultados e validações do método anterior.

O objetivo será facilitar a comparação entre os algoritmos.

### Etapa 5 — Cálculo da matriz inversa

Implementar o `MatrixInverseService`.

O serviço deverá:

1. Receber a matriz A.
2. Criar a matriz identidade de mesma dimensão.
3. Resolver um sistema para cada coluna da identidade.
4. Utilizar o método numérico selecionado.
5. Armazenar cada solução como uma coluna da matriz inversa.
6. Montar e retornar a matriz inversa.
7. Verificar a qualidade do resultado.

O processo será realizado separadamente para Gauss-Jacobi e Gauss-Seidel.

### Etapa 6 — Cálculo dos deslocamentos

Implementar o `DisplacementService`.

O serviço deverá:

1. Receber a matriz inversa calculada.
2. Receber o vetor b.
3. Calcular o vetor de deslocamentos:

   $$
   \begin{aligned}
   \boldsymbol{d} &= \boldsymbol{A}^{-1}\boldsymbol{b}
   \end{aligned}
   $$

4. Apresentar os deslocamentos encontrados.
5. Verificar individualmente o módulo de cada deslocamento.
6. Identificar possíveis danos físicos quando o limite de 0,4 cm for ultrapassado.

### Etapa 7 — Comparação e análise dos resultados

Implementar o `ComparisonService`.

Serão comparados:

- Matriz inversa calculada por cada método.
- Vetor de deslocamentos.
- Erro final.
- Resíduo final.
- Quantidade de iterações.
- Estado da convergência.
- Deslocamentos que ultrapassam o limite físico.

Também será realizada a análise do sistema de referência e de diferentes matrizes e vetores informados pelo usuário.

### Etapa 8 — Interface, testes e documentação

Implementar os menus e fluxos da aplicação.

Realizar testes com os dados de referência e com entradas personalizadas.

Finalizar a documentação com instruções de compilação, execução, funcionalidades e exemplos de utilização.
