// Guarda de inclusao e constantes globais do modulo de cadastro
#ifndef CADASTRO_H
#define CADASTRO_H

#define MAX 100
#define ARQUIVO_EQUIPAMENTOS "equipamentos.dat"

// Definicao da estrutura de dados de um equipamento
typedef struct {
	int codigo;
	char nome[50];
	int memoria;
} Equipamento;

// Prototipos das funcoes de manipulacao e persistencia de equipamentos
void limparBuffer(void);
void cadastrar(Equipamento equipamentos[], int *total);
void listar(Equipamento equipamentos[], int total);
int pesquisar(Equipamento equipamentos[], int total, int codigo);
void atualizar(Equipamento equipamentos[], int total);
void excluir(Equipamento equipamentos[], int *total);
void ordenar(Equipamento equipamentos[], int total);
int somarMemoria(const Equipamento equipamentos[], int total);
int salvarArquivo(Equipamento equipamentos[], int total);
int carregarArquivo(Equipamento equipamentos[], int *total);

#endif
