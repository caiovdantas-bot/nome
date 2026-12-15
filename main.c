#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cadastro.h"
#include "chamado.h"

// Prototipos das funcoes de fila, pilha e relatorio
void inicializarFila(Fila *fila);
void inicializarPilha(Pilha *pilha);
void registrarChamado(Fila *fila, int *proximoCodigo, const Equipamento equipamentos[], int quantidade);
void atenderChamado(Fila *fila, Pilha *historico);
void consultarUltimo(const Pilha *historico);
void desfazerRegistro(Pilha *historico);
void listarFila(const Fila *fila);
void relatorio(const Equipamento equipamentos[], int quantidade, const Fila *fila, const Pilha *historico);

// Inicializacao das estruturas e carregamento inicial dos dados
int main(void) {
    Equipamento equipamentos[MAX];
    Fila fila;
    Pilha historico;

    int quantidade = 0;
    int proximoCodigo = 1;
    int opcao;
    int codigo;
    int posicao;

    inicializarFila(&fila);
    inicializarPilha(&historico);
    carregarArquivo(equipamentos, &quantidade);

    // Loop principal do menu e roteamento das opcoes
    do {
        printf("\n============================\n");
        printf("       CENTRAL DE TI\n");
        printf("============================\n");
        printf("1 - Cadastrar equipamento\n");
        printf("2 - Listar equipamentos\n");
        printf("3 - Pesquisar equipamento\n");
        printf("4 - Atualizar equipamento\n");
        printf("5 - Excluir equipamento\n");
        printf("6 - Ordenar equipamentos\n");
        printf("7 - Registrar chamado\n");
        printf("8 - Atender chamado\n");
        printf("9 - Consultar ultimo atendimento\n");
        printf("10 - Desfazer ultimo registro\n");
        printf("11 - Listar fila de chamados\n");
        printf("12 - Gerar relatorio\n");
        printf("13 - Salvar equipamentos\n");
        printf("0 - Sair\n");
        printf("\nEscolha: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida!\n");
            limparBuffer();
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1:
                cadastrar(equipamentos, &quantidade);
                break;
            case 2:
                listar(equipamentos, quantidade);
                break;
            case 3:
                printf("Codigo: ");
                if (scanf("%d", &codigo) != 1) {
                    printf("Codigo invalido!\n");
                    limparBuffer();
                    break;
                }
                limparBuffer();

                posicao = pesquisar(equipamentos, quantidade, codigo);
                if (posicao != -1) {
                    printf("Nome: %s\n", equipamentos[posicao].nome);
                    printf("RAM: %d GB\n", equipamentos[posicao].memoria);
                } else {
                    printf("Nao encontrado!\n");
                }
                break;
            case 4:
                atualizar(equipamentos, quantidade);
                break;
            case 5:
                excluir(equipamentos, &quantidade);
                break;
            case 6:
                ordenar(equipamentos, quantidade);
                listar(equipamentos, quantidade);
                break;
            case 7:
                registrarChamado(&fila, &proximoCodigo, equipamentos, quantidade);
                break;
            case 8:
                atenderChamado(&fila, &historico);
                break;
            case 9:
                consultarUltimo(&historico);
                break;
            case 10:
                desfazerRegistro(&historico);
                break;
            case 11:
                listarFila(&fila);
                break;
            case 12:
                relatorio(equipamentos, quantidade, &fila, &historico);
                break;
            case 13:
                salvarArquivo(equipamentos, quantidade);
                break;
            case 0:
                salvarArquivo(equipamentos, quantidade);
                printf("Sistema encerrado!\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}

// Inicializacao das estruturas de fila e pilha
void inicializarFila(Fila *fila) {
    fila->inicio = 0;
    fila->fim = 0;
    fila->total = 0;
}

void inicializarPilha(Pilha *pilha) {
    pilha->topo = -1;
}

// Registro de novos chamados na fila circular (FIFO) com validacao de equipamento
void registrarChamado(Fila *fila, int *proximoCodigo, const Equipamento equipamentos[], int quantidade) {
    if (fila->total >= MAX_FILA) {
        printf("Fila de chamados cheia!\n");
        return;
    }

    Chamado novo;

    printf("Codigo do equipamento: ");
    if (scanf("%d", &novo.codigoEquipamento) != 1) {
        printf("Codigo invalido!\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    if (pesquisar((Equipamento *)equipamentos, quantidade, novo.codigoEquipamento) == -1) {
        printf("Equipamento nao cadastrado!\n");
        return;
    }

    printf("Descricao do problema: ");
    if (fgets(novo.descricao, sizeof(novo.descricao), stdin) == NULL) {
        return;
    }
    novo.descricao[strcspn(novo.descricao, "\n")] = '\0';

    novo.id = (*proximoCodigo)++;
    fila->itens[fila->fim] = novo;
    fila->fim = (fila->fim + 1) % MAX_FILA;
    fila->total++;

    printf("Chamado #%d registrado na fila!\n", novo.id);
}

// Atendimento de chamados e movimentacao para o historico (LIFO)
void atenderChamado(Fila *fila, Pilha *historico) {
    if (fila->total == 0) {
        printf("Nenhum chamado na fila para atender.\n");
        return;
    }

    if (historico->topo >= MAX_PILHA - 1) {
        printf("Historico cheio! Nao e possivel registrar mais atendimentos.\n");
        return;
    }

    Chamado atendido = fila->itens[fila->inicio];
    fila->inicio = (fila->inicio + 1) % MAX_FILA;
    fila->total--;

    historico->topo++;
    historico->itens[historico->topo] = atendido;

    printf("Chamado #%d (Equip. %d: %s) atendido e movido para o historico.\n",
           atendido.id, atendido.codigoEquipamento, atendido.descricao);
}

// Consulta e remocao do ultimo registro no historico
void consultarUltimo(const Pilha *historico) {
    if (historico->topo < 0) {
        printf("Nenhum atendimento no historico.\n");
        return;
    }

    Chamado ultimo = historico->itens[historico->topo];
    printf("\n--- ULTIMO ATENDIMENTO ---\n");
    printf("Chamado #%d | Equipamento: %d | Descricao: %s\n",
           ultimo.id, ultimo.codigoEquipamento, ultimo.descricao);
}

void desfazerRegistro(Pilha *historico) {
    if (historico->topo < 0) {
        printf("Historico vazio; nada para desfazer.\n");
        return;
    }

    Chamado removido = historico->itens[historico->topo];
    historico->topo--;
    printf("Ultimo registro de atendimento (#%d - %s) removido do historico.\n",
           removido.id, removido.descricao);
}

// Listagem da fila circular de chamados
void listarFila(const Fila *fila) {
    if (fila->total == 0) {
        printf("Fila de chamados vazia.\n");
        return;
    }

    printf("\n--- FILA DE CHAMADOS (%d) ---\n", fila->total);
    for (int i = 0; i < fila->total; i++) {
        int idx = (fila->inicio + i) % MAX_FILA;
        Chamado c = fila->itens[idx];
        printf("%d. Chamado #%d | Equip. %d | %s\n",
               i + 1, c.id, c.codigoEquipamento, c.descricao);
    }
}

// Geracao do relatorio consolidado do sistema
void relatorio(const Equipamento equipamentos[], int quantidade,
               const Fila *fila, const Pilha *historico) {
    int totalMemoria = somarMemoria(equipamentos, quantidade);

    printf("\n============================\n");
    printf("     RELATORIO GERAL TI\n");
    printf("============================\n");
    printf("Total de equipamentos  : %d\n", quantidade);
    printf("RAM total combinada    : %d GB\n", totalMemoria);
    printf("Chamados na fila       : %d\n", fila->total);
    printf("Atendimentos concluidos: %d\n", historico->topo + 1);
}
