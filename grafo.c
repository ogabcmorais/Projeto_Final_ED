/*grafo.c - Implementacao do TAD Grafo e do algoritmo de Kahn */
 
#include <stdlib.h>
#include <string.h>
#include "grafo.h"

/* nó da lista de adjacencia: guarda o destino de uma aresta. */
typedef struct no {
    int destino;
    struct no *prox;
} No;

struct grafo {
    int n;                    /* numero de vertices                       */
    char (*nomes)[TAM_NOME];  /* nomes[v] = nome do vertice v             */
    No **inicio;              /* inicio[v] = primeiro no da lista de v    */
    No **fim;                 /* fim[v] = ultimo no (insercao no final)   */
};

Grafo *grafo_criar(int n) {
    if (n <= 0) return NULL;
    Grafo *g = malloc(sizeof(Grafo));
    if (g == NULL) return NULL;
    g->n = n;
    g->nomes = calloc(n, sizeof *g->nomes);
    g->inicio = calloc(n, sizeof(No *));
    g->fim = calloc(n, sizeof(No *));
    if (g->nomes == NULL || g->inicio == NULL || g->fim == NULL) {
        free(g->nomes);
        free(g->inicio);
        free(g->fim);
        free(g);
        return NULL;
    }
    return g;
}

void grafo_destruir(Grafo *g) {
    if (g == NULL) return;
    for (int v = 0; v < g->n; v++) {
        No *p = g->inicio[v];
        while (p != NULL) {
            No *aux = p->prox;
            free(p);
            p = aux;
        }
    }
    free(g->nomes);
    free(g->inicio);
    free(g->fim);
    free(g);
}

int grafo_num_vertices(const Grafo *g) {
    return g->n;
}

int grafo_definir_nome(Grafo *g, int v, const char *nome) {
    if (v < 0 || v >= g->n || strlen(nome) >= TAM_NOME) return 0;
    strcpy(g->nomes[v], nome);
    return 1;
}

const char *grafo_nome(const Grafo *g, int v) {
    return g->nomes[v];
}

int grafo_buscar_vertice(const Grafo *g, const char *nome) {
    for (int v = 0; v < g->n; v++)
        if (strcmp(g->nomes[v], nome) == 0) return v;
    return -1;
}

int grafo_inserir_aresta(Grafo *g, int origem, int destino) {
    if (origem < 0 || origem >= g->n || destino < 0 || destino >= g->n) return 0;
    No *novo = malloc(sizeof(No));
    if (novo == NULL) return 0;
    novo->destino = destino;
    novo->prox = NULL;
    /*insere no final da lista para manter a ordem em que as arestas foram lidas*/
    if (g->inicio[origem] == NULL) g->inicio[origem] = novo;
    else g->fim[origem]->prox = novo;
    g->fim[origem] = novo;
    return 1;
}

int grafo_ordenacao_topologica(const Grafo *g, int *ordem) {
    int n = g->n;
    int *grau = calloc(n, sizeof(int));   /*grau de entrada de cada vertice*/
    int *fila = malloc(n * sizeof(int));  /*fila dos vertices com grau 0*/
    if (grau == NULL || fila == NULL) {
        free(grau);
        free(fila);
        return -1;
    }
    int ini = 0, fimFila = 0;  /*a fila ocupa fila[ini..fimFila-1]*/
    int qtd = 0;               /*quantos vertices ja entraram na ordem*/

    /* Passo 1: calcular o grau de entrada de cada vertice - O(n + m) */
    for (int v = 0; v < n; v++)
        for (No *p = g->inicio[v]; p != NULL; p = p->prox)
            grau[p->destino]++;

    /* Passo 2: colocar na fila todos os vertices sem dependencias - O(n) */
    for (int v = 0; v < n; v++)
        if (grau[v] == 0)
            fila[fimFila++] = v;

    /* Passo 3: retirar da fila, colocar na ordem e "remover" suas arestas - O(n + m) */
    while (ini < fimFila) {
        int u = fila[ini++];
        ordem[qtd++] = u;
        for (No *p = g->inicio[u]; p != NULL; p = p->prox) {
            int v = p->destino;
            grau[v]--;
            if (grau[v] == 0)
                fila[fimFila++] = v;
        }
    }

    free(grau);
    free(fila);
    return qtd;  /*qtd < n, sobraram vertices: existe ciclo*/
}
