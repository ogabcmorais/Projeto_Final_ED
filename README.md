# Ordenação topológica — algoritmo de Kahn

- **Nome:** _Gabriel Costa Morais_
- **Matrícula:** _20250114526_
- **Algoritmo escolhido:** 7. Ordenação topológica (algoritmo de Kahn)
- **Vídeo:** _https://youtu.be/2IV2MBGftyU?si_

## Arquivos

| Arquivo | Conteúdo |
|---|---|
| `grafo.h` | Interface do TAD Grafo (grafo direcionado) |
| `grafo.c` | Implementação do TAD (listas de adjacência) e do algoritmo de Kahn |
| `main.c` | Leitura da entrada, chamada do algoritmo e impressão do resultado |
| `entrada1.txt` | Exemplo sem ciclo (disciplinas e pré-requisitos) |
| `entrada2.txt` | Exemplo com ciclo |

## Como compilar

```
gcc -Wall -std=c99 -o topologica main.c grafo.c
```

## Como executar

Passe o arquivo de entrada como argumento:

```
./topologica entrada1.txt
```

No Windows (PowerShell ou prompt de comando): `.\topologica.exe entrada1.txt`.

Também funciona por redirecionamento (`./topologica < entrada1.txt`, exceto no PowerShell) ou rodando `./topologica` sem argumento e digitando a entrada no terminal.

## Formato da entrada

```
n m
nome_1 nome_2 ... nome_n
a_1 b_1
a_2 b_2
...
a_m b_m
```

- `n` é o número de vértices (n > 0) e `m` é o número de arestas (m ≥ 0).
- Em seguida vêm os `n` nomes dos vértices, separados por espaço ou por quebra de linha. Cada nome não pode ter espaços e pode ter até 63 caracteres. Não pode haver nomes repetidos.
- Cada uma das `m` linhas seguintes tem dois nomes `a b`, o que significa **"a deve vir antes de b"** (b depende de a, ou seja, a é pré-requisito de b). Os dois nomes precisam estar entre os `n` nomes informados.

## Saída

- Se o grafo não tem ciclo, o programa mostra uma ordenação topológica, numerada.
- Se o grafo tem ciclo, o programa informa que não existe ordenação topológica, diz quantos vértices conseguiu ordenar e lista os vértices que estão em um ciclo ou que dependem de um ciclo.

Quando há mais de uma ordenação válida, o programa mostra a que o algoritmo de Kahn encontra com uma fila (FIFO), começando pelos vértices na ordem em que foram informados.

## Exemplo 1 (sem ciclo)

Entrada (`entrada1.txt`):

```
6 5
Calculo1 IntroProg MatDiscreta Calculo2 EstDados Grafos
Calculo1 Calculo2
IntroProg EstDados
MatDiscreta EstDados
MatDiscreta Grafos
EstDados Grafos
```

Saída esperada:

```
Ordenacao topologica:
1. Calculo1
2. IntroProg
3. MatDiscreta
4. Calculo2
5. EstDados
6. Grafos
```

## Exemplo 2 (com ciclo)

Entrada (`entrada2.txt`):

```
4 4
Calculo1 Fisica1 Fisica2 Fisica3
Calculo1 Fisica1
Fisica1 Fisica2
Fisica2 Fisica3
Fisica3 Fisica1
```

Saída esperada:

```
O grafo possui ciclo (dependencia circular): nao existe ordenacao topologica.
Foi possivel ordenar 1 de 4 vertices.
Vertices em ciclo ou que dependem de um ciclo: Fisica1 Fisica2 Fisica3
```

## Complexidade

O algoritmo de Kahn roda em tempo **O(n + m)** e usa memória extra **O(n)** (vetor de graus de entrada e fila). A leitura da entrada busca cada nome com uma busca linear, o que custa O(n · m) no pior caso; essa etapa é separada do algoritmo.
