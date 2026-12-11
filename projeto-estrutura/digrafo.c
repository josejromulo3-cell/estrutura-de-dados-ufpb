#include <stdio.h>
#include <stdlib.h>
#include "digrafo.h"

typedef struct no_adjacencia {
    int vertice;
    struct no_adjacencia *proximo;
} NoAdjacencia;

typedef struct {
    NoAdjacencia *inicio;
    NoAdjacencia *fim;
} ListaAdjacencia;

struct digrafo {
    int total_vertices;
    int total_arestas;
    ListaAdjacencia *listas;
};

Digrafo *digrafo_criar(int total_vertices) {
    if (total_vertices < 0) {
        return NULL;
    }

    Digrafo *d = malloc(sizeof(Digrafo));
    if (d == NULL) {
        return NULL;
    }

    d->total_vertices = total_vertices;
    d->total_arestas = 0;
    d->listas = NULL;

    if (total_vertices > 0) {
        d->listas = calloc((size_t)total_vertices, sizeof(ListaAdjacencia));
        if (d->listas == NULL) {
            free(d);
            return NULL;
        }
    }

    return d;
}

void digrafo_destruir(Digrafo *d) {
    if (d == NULL) {
        return;
    }

    for (int u = 0; u < d->total_vertices; u++) {
        NoAdjacencia *atual = d->listas[u].inicio;
        while (atual != NULL) {
            NoAdjacencia *prox = atual->proximo;
            free(atual);
            atual = prox;
        }
    }

    free(d->listas);
    free(d);
}

int digrafo_adicionar_aresta(Digrafo *d, int origem, int destino) {
    if (d == NULL) {
        return 0;
    }
    if (origem < 0 || origem >= d->total_vertices) {
        return 0;
    }
    if (destino < 0 || destino >= d->total_vertices) {
        return 0;
    }

    NoAdjacencia *novo = malloc(sizeof(NoAdjacencia));
    if (novo == NULL) {
        return 0;
    }

    novo->vertice = destino;
    novo->proximo = NULL;

    if (d->listas[origem].inicio == NULL) {
        d->listas[origem].inicio = novo;
        d->listas[origem].fim = novo;
    } else {
        d->listas[origem].fim->proximo = novo;
        d->listas[origem].fim = novo;
    }

    d->total_arestas++;
    return 1;
}

int digrafo_num_vertices(const Digrafo *d) {
    if (d == NULL) {
        return -1;
    }
    return d->total_vertices;
}

void digrafo_exibir(const Digrafo *d) {
    if (d == NULL) {
        return;
    }

    printf("Listas de adjacencia (%d vertices, %d arestas):\n",
           d->total_vertices, d->total_arestas);

    if (d->total_vertices == 0) {
        printf("  (grafo vazio)\n");
        return;
    }

    for (int u = 0; u < d->total_vertices; u++) {
        printf("  %d ->", u);
        const NoAdjacencia *atual = d->listas[u].inicio;
        if (atual == NULL) {
            printf(" (nenhum)");
        } else {
            while (atual != NULL) {
                printf(" %d", atual->vertice);
                atual = atual->proximo;
            }
        }
        printf("\n");
    }
}

StatusTopologico digrafo_ordenar_kahn(const Digrafo *d, int *resultado, int *total_ordenados) {
    if (d == NULL) {
        return TOPO_ERRO_PARAMETRO;
    }

    int n = d->total_vertices;

    if (n == 0) {
        if (total_ordenados != NULL) {
            *total_ordenados = 0;
        }
        return TOPO_SUCESSO;
    }

    if (resultado == NULL) {
        return TOPO_ERRO_PARAMETRO;
    }

    int *graus_entrada = calloc((size_t)n, sizeof(int));
    int *fila = malloc((size_t)n * sizeof(int));
    if (graus_entrada == NULL || fila == NULL) {
        free(graus_entrada);
        free(fila);
        return TOPO_ERRO_MEMORIA;
    }

    for (int u = 0; u < n; u++) {
        const NoAdjacencia *atual = d->listas[u].inicio;
        while (atual != NULL) {
            graus_entrada[atual->vertice]++;
            atual = atual->proximo;
        }
    }

    int inicio_fila = 0;
    int fim_fila = 0;
    for (int v = 0; v < n; v++) {
        if (graus_entrada[v] == 0) {
            fila[fim_fila++] = v;
        }
    }

    int processados = 0;
    while (inicio_fila < fim_fila) {
        int u = fila[inicio_fila++];
        resultado[processados++] = u;

        const NoAdjacencia *atual = d->listas[u].inicio;
        while (atual != NULL) {
            int w = atual->vertice;
            graus_entrada[w]--;
            if (graus_entrada[w] == 0) {
                fila[fim_fila++] = w;
            }
            atual = atual->proximo;
        }
    }

    free(fila);
    free(graus_entrada);

    if (processados < n) {
        if (total_ordenados != NULL) {
            *total_ordenados = 0;
        }
        return TOPO_CICLO;
    }

    if (total_ordenados != NULL) {
        *total_ordenados = processados;
    }
    return TOPO_SUCESSO;
}
