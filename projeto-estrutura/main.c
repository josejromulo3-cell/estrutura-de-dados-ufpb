#include <stdio.h>
#include <stdlib.h>
#include "digrafo.h"

int main(void) {
    int num_vertices = 0;
    int num_arestas = 0;

    if (scanf("%d %d", &num_vertices, &num_arestas) != 2) {
        fprintf(stderr, "Erro: entrada invalida. Informe V e E.\n");
        return 1;
    }

    if (num_vertices < 0 || num_arestas < 0) {
        fprintf(stderr, "Erro: V e E devem ser maiores ou iguais a zero.\n");
        return 1;
    }

    Digrafo *d = digrafo_criar(num_vertices);
    if (d == NULL) {
        fprintf(stderr, "Erro: falha ao alocar memoria para o digrafo.\n");
        return 1;
    }

    for (int i = 0; i < num_arestas; i++) {
        int u = 0;
        int v = 0;
        if (scanf("%d %d", &u, &v) != 2) {
            fprintf(stderr, "Erro: falha ao ler a aresta %d.\n", i + 1);
            digrafo_destruir(d);
            return 1;
        }
        if (!digrafo_adicionar_aresta(d, u, v)) {
            if (num_vertices == 0) {
                fprintf(stderr, "Erro: nao e possivel inserir arestas em um grafo com 0 vertices.\n");
            } else {
                fprintf(stderr, "Erro: aresta (%d -> %d) invalida (vertices devem estar em 0..%d).\n",
                        u, v, num_vertices - 1);
            }
            digrafo_destruir(d);
            return 1;
        }
    }

    digrafo_exibir(d);
    printf("\n");

    int *ordem = NULL;
    if (num_vertices > 0) {
        ordem = malloc((size_t)num_vertices * sizeof(int));
        if (ordem == NULL) {
            fprintf(stderr, "Erro: falha ao alocar vetor de resultado.\n");
            digrafo_destruir(d);
            return 1;
        }
    }

    int total_ordenados = 0;
    StatusTopologico status = digrafo_ordenar_kahn(d, ordem, &total_ordenados);

    if (status == TOPO_SUCESSO) {
        printf("Ordenacao topologica:");
        if (total_ordenados == 0) {
            printf(" (vazia)\n");
        } else {
            for (int i = 0; i < total_ordenados; i++) {
                printf(" %d", ordem[i]);
            }
            printf("\n");
        }
    } else if (status == TOPO_CICLO) {
        printf("Ciclo detectado: o grafo nao possui ordenacao topologica.\n");
    } else {
        fprintf(stderr, "Erro ao executar o algoritmo de Kahn.\n");
        free(ordem);
        digrafo_destruir(d);
        return 1;
    }

    free(ordem);
    digrafo_destruir(d);
    return 0;
}
