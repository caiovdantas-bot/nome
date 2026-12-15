#ifndef CHAMADOS_H
#define CHAMADOS_H

#include "cadastro.h"

#define MAX_FILA 100
#define MAX_PILHA 100

typedef struct {
    int id;
    int codigoEquipamento;
    char descricao[120];
} Chamado;

typedef struct {
    Chamado itens[MAX_FILA];
    int inicio;
    int fim;
    int total;
} Fila;

typedef struct {
    Chamado itens[MAX_PILHA];
    int topo;
} Pilha;

void inicializarFila(Fila *fila);
void inicializarPilha(Pilha *pilha);
void registrarChamado(Fila *fila, int *proximoCodigo);
void atenderChamado(Fila *fila, Pilha *historico);
void consultarUltimo(const Pilha *historico);
void desfazerRegistro(Pilha *historico);
void listarFila(const Fila *fila);
void relatorio(const Equipamento equipamentos[], int quantidade,
               const Fila *fila, const Pilha *historico);

#endif
