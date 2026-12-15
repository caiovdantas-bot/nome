#include <stdio.h>
#include <string.h>
#include "cadastro.h"

// Limpeza do buffer de entrada
void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

// Persistencia em arquivo binario (carregar e salvar)
int carregarArquivo(Equipamento equipamentos[], int *total) {
    FILE *arq = fopen(ARQUIVO_EQUIPAMENTOS, "rb");
    *total = 0;

    if (arq == NULL) {
        return 0;
    }

    size_t lidos = fread(equipamentos, sizeof(Equipamento), MAX, arq);
    *total = (int)lidos;
    fclose(arq);
    return 1;
}

int salvarArquivo(Equipamento equipamentos[], int total) {
    FILE *arq = fopen(ARQUIVO_EQUIPAMENTOS, "wb");
    if (arq == NULL) {
        printf("Erro ao salvar equipamentos!\n");
        return 0;
    }

    fwrite(equipamentos, sizeof(Equipamento), (size_t)total, arq);
    fclose(arq);
    printf("Equipamentos salvos com sucesso!\n");
    return 1;
}

// Cadastro e listagem de equipamentos
void cadastrar(Equipamento equipamentos[], int *total) {
    if (*total >= MAX) {
        printf("Limite de equipamentos atingido (%d)!\n", MAX);
        return;
    }

    Equipamento novo;

    printf("Codigo do equipamento: ");
    if (scanf("%d", &novo.codigo) != 1) {
        printf("Codigo invalido!\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    if (pesquisar(equipamentos, *total, novo.codigo) != -1) {
        printf("Ja existe um equipamento com esse codigo!\n");
        return;
    }

    printf("Nome do equipamento: ");
    if (fgets(novo.nome, sizeof(novo.nome), stdin) == NULL) {
        return;
    }
    novo.nome[strcspn(novo.nome, "\n")] = '\0';

    printf("Memoria RAM (GB): ");
    if (scanf("%d", &novo.memoria) != 1 || novo.memoria < 0) {
        printf("Memoria invalida!\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    equipamentos[*total] = novo;
    (*total)++;
    printf("Equipamento cadastrado com sucesso!\n");
}

void listar(Equipamento equipamentos[], int total) {
    if (total == 0) {
        printf("Nenhum equipamento cadastrado.\n");
        return;
    }

    printf("\n--- EQUIPAMENTOS CADASTRADOS ---\n");
    for (int i = 0; i < total; i++) {
        printf("[%d] Codigo: %d | Nome: %s | RAM: %d GB\n",
               i + 1,
               equipamentos[i].codigo,
               equipamentos[i].nome,
               equipamentos[i].memoria);
    }
}

// Busca, atualizacao e exclusao por codigo
int pesquisar(Equipamento equipamentos[], int total, int codigo) {
    for (int i = 0; i < total; i++) {
        if (equipamentos[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

void atualizar(Equipamento equipamentos[], int total) {
    int codigo;
    printf("Codigo do equipamento a atualizar: ");
    if (scanf("%d", &codigo) != 1) {
        printf("Codigo invalido!\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    int pos = pesquisar(equipamentos, total, codigo);
    if (pos == -1) {
        printf("Equipamento nao encontrado!\n");
        return;
    }

    printf("Novo nome (atual: %s): ", equipamentos[pos].nome);
    if (fgets(equipamentos[pos].nome, sizeof(equipamentos[pos].nome), stdin) != NULL) {
        equipamentos[pos].nome[strcspn(equipamentos[pos].nome, "\n")] = '\0';
    }

    printf("Nova memoria RAM em GB (atual: %d): ", equipamentos[pos].memoria);
    if (scanf("%d", &equipamentos[pos].memoria) != 1 || equipamentos[pos].memoria < 0) {
        printf("Memoria invalida!\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    printf("Equipamento atualizado com sucesso!\n");
}

void excluir(Equipamento equipamentos[], int *total) {
    int codigo;
    printf("Codigo do equipamento a excluir: ");
    if (scanf("%d", &codigo) != 1) {
        printf("Codigo invalido!\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    int pos = pesquisar(equipamentos, *total, codigo);
    if (pos == -1) {
        printf("Equipamento nao encontrado!\n");
        return;
    }

    for (int i = pos; i < *total - 1; i++) {
        equipamentos[i] = equipamentos[i + 1];
    }
    (*total)--;
    printf("Equipamento excluido com sucesso!\n");
}

// Ordenacao por codigo e calculo da memoria total
void ordenar(Equipamento equipamentos[], int total) {
    if (total < 2) {
        return;
    }

    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - 1 - i; j++) {
            if (equipamentos[j].codigo > equipamentos[j + 1].codigo) {
                Equipamento temp = equipamentos[j];
                equipamentos[j] = equipamentos[j + 1];
                equipamentos[j + 1] = temp;
            }
        }
    }
}

int somarMemoria(const Equipamento equipamentos[], int total) {
    int totalMemoria = 0;
    for (int i = 0; i < total; i++) {
        totalMemoria += equipamentos[i].memoria;
    }
    return totalMemoria;
}
