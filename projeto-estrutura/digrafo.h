#ifndef DIGRAFO_H
#define DIGRAFO_H

typedef struct digrafo Digrafo;

typedef enum {
    TOPO_SUCESSO = 0,
    TOPO_CICLO = 1,
    TOPO_ERRO_PARAMETRO = -1,
    TOPO_ERRO_MEMORIA = -2
} StatusTopologico;

Digrafo *digrafo_criar(int total_vertices);
void digrafo_destruir(Digrafo *d);
int digrafo_adicionar_aresta(Digrafo *d, int origem, int destino);
int digrafo_num_vertices(const Digrafo *d);
void digrafo_exibir(const Digrafo *d);
StatusTopologico digrafo_ordenar_kahn(const Digrafo *d, int *resultado, int *total_ordenados);

#endif
