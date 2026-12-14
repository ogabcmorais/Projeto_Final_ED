#include <stdio.h>
#include <stdlib.h>
#include "grafo.h"

int main(int argc, char *argv[]) {
    int n, m;
    char nome[TAM_NOME], a[TAM_NOME], b[TAM_NOME];

    /*passa os arquivos como argumento (./topologica entrada1.txt ou ./topologica entrada1.txt),
       a entrada e lida desse arquivo*/
    if (argc > 1 && freopen(argv[1], "r", stdin) == NULL) {
        fprintf(stderr, "Nao foi possivel abrir o arquivo: %s\n", argv[1]);
        return 1;
    }


    if (scanf("%d %d", &n, &m) != 2 || n <= 0 || m < 0) {
        fprintf(stderr, "Entrada invalida: esperado 'n m' com n > 0 e m >= 0.\n");
        return 1;
    }

    Grafo *g = grafo_criar(n);
    if (g == NULL) {
        fprintf(stderr, "Erro ao criar o grafo.\n");
        return 1;
    }

    /*leitura dos nomes dos vertices*/
    for (int v = 0; v < n; v++) {
        if (scanf("%63s", nome) != 1) {
            fprintf(stderr, "Entrada invalida: faltam nomes de vertices.\n");
            grafo_destruir(g);
            return 1;
        }
        if (grafo_buscar_vertice(g, nome) != -1) {
            fprintf(stderr, "Vertice repetido: %s\n", nome);
            grafo_destruir(g);
            return 1;
        }
        grafo_definir_nome(g, v, nome);
    }

    /*lê as arestas*/
    for (int i = 0; i < m; i++) {
        if (scanf("%63s %63s", a, b) != 2) {
            fprintf(stderr, "Entrada invalida: faltam arestas.\n");
            grafo_destruir(g);
            return 1;
        }
        int u = grafo_buscar_vertice(g, a);
        int v = grafo_buscar_vertice(g, b);
        if (u == -1 || v == -1) {
            fprintf(stderr, "Aresta com vertice desconhecido: %s %s\n", a, b);
            grafo_destruir(g);
            return 1;
        }
        grafo_inserir_aresta(g, u, v);
    }

    int *ordem = malloc(n * sizeof(int));
    int qtd = (ordem != NULL) ? grafo_ordenacao_topologica(g, ordem) : -1;
    if (qtd < 0) {
        fprintf(stderr, "Erro de memoria.\n");
        free(ordem);
        grafo_destruir(g);
        return 1;
    }

    if (qtd == n) {
        printf("Ordenacao topologica:\n");
        for (int i = 0; i < n; i++)
            printf("%d. %s\n", i + 1, grafo_nome(g, ordem[i]));
    } else {
        /*marca quem entrou na ordem para listar quem ficou de fora*/
        int *colocado = calloc(n, sizeof(int));
        printf("O grafo possui ciclo (dependencia circular): nao existe ordenacao topologica.\n");
        printf("Foi possivel ordenar %d de %d vertices.\n", qtd, n);
        printf("Vertices em ciclo ou que dependem de um ciclo:");
        if (colocado != NULL) {
            for (int i = 0; i < qtd; i++) colocado[ordem[i]] = 1;
            for (int v = 0; v < n; v++)
                if (!colocado[v]) printf(" %s", grafo_nome(g, v));
        }
        printf("\n");
        free(colocado);
    }

    free(ordem);
    grafo_destruir(g);
    return 0;
}
