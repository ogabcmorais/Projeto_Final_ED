/*grafo.h - Interface do TAD Grafo (grafo direcionado com listas de adjacencia)*/

#ifndef GRAFO_H
#define GRAFO_H

#define TAM_NOME 64

typedef struct grafo Grafo;

/*cria um grafo com n vertices (0..n-1) e nenhuma aresta (retorna NULL em caso de erro.*/
Grafo *grafo_criar(int n);

/*libera toda a memoria usada pelo grafo.*/
void grafo_destruir(Grafo *g);

/*numero de vertices do grafo.*/
int grafo_num_vertices(const Grafo *g);

/*da um nome ao vertice v (retorna 1 em caso de sucesso e 0 em caso de erro.)*/
int grafo_definir_nome(Grafo *g, int v, const char *nome);

/*nome do vertice v.*/
const char *grafo_nome(const Grafo *g, int v);

/*indice do vertice com esse nome ou -1 se nao existir.*/
int grafo_buscar_vertice(const Grafo *g, const char *nome);

/*insere a aresta origem -> destino (retorna 1 em caso de sucesso e 0 em caso de erro.)*/
int grafo_inserir_aresta(Grafo *g, int origem, int destino);

/*função principal! logo irei falar sobre ela*/
int grafo_ordenacao_topologica(const Grafo *g, int *ordem);

#endif
