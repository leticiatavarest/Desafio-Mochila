#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ITENS 10 // capacidade máxima da mochila

// --- Estrutura que representa um item da mochila ---
typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;

// --- Protótipos das funções ---
void inserirItem(Item mochila[], int *total);
void removerItem(Item mochila[], int *total);
void listarItens(Item mochila[], int total);
void buscarItem(Item mochila[], int total);
int buscarIndice(Item mochila[], int total, char nome[]);

int main() {
    Item mochila[MAX_ITENS];
    int total = 0;
    int opcao;

    do {
        printf("\n===== SISTEMA DE MOCHILA - JOGO DE SOBREVIVENCIA =====\n");
        printf("1. Cadastrar item\n");
        printf("2. Remover item\n");
        printf("3. Listar itens\n");
        printf("4. Buscar item\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar(); // limpa o buffer do Enter

        switch(opcao) {
            case 1:
                inserirItem(mochila, &total);
                listarItens(mochila, total);
                break;
            case 2:
                removerItem(mochila, &total);
                listarItens(mochila, total);
                break;
            case 3:
                listarItens(mochila, total);
                break;
            case 4:
                buscarItem(mochila, total);
                break;
            case 0:
                printf("\nEncerrando o sistema...\n");
                break;
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
    } while(opcao != 0);

    return 0;
}

// --- Função para inserir um novo item ---
void inserirItem(Item mochila[], int *total) {
    if (*total >= MAX_ITENS) {
        printf("\nMochila cheia! Não é possível adicionar mais itens.\n");
        return;
    }

    Item novo;
    printf("\n=== CADASTRO DE ITEM ===\n");
    printf("Nome: ");
    fgets(novo.nome, sizeof(novo.nome), stdin);
    novo.nome[strcspn(novo.nome, "\n")] = '\0'; // remove o \n

    printf("Tipo (ex: arma, municao, cura): ");
    fgets(novo.tipo, sizeof(novo.tipo), stdin);
    novo.tipo[strcspn(novo.tipo, "\n")] = '\0';

    printf("Quantidade: ");
    scanf("%d", &novo.quantidade);
    getchar();

    mochila[*total] = novo;
    (*total)++;

    printf("\nItem cadastrado com sucesso!\n");
}

// --- Função para remover item pelo nome ---
void removerItem(Item mochila[], int *total) {
    if (*total == 0) {
        printf("\nA mochila está vazia. Nenhum item para remover.\n");
        return;
    }

    char nome[30];
    printf("\nDigite o nome do item a remover: ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0';

    int indice = buscarIndice(mochila, *total, nome);
    if (indice == -1) {
        printf("\nItem não encontrado.\n");
        return;
    }

    // desloca os itens à esquerda
    for (int i = indice; i < *total - 1; i++) {
        mochila[i] = mochila[i + 1];
    }
    (*total)--;

    printf("\nItem removido com sucesso!\n");
}

// --- Função para listar todos os itens ---
void listarItens(Item mochila[], int total) {
    printf("\n=== ITENS NA MOCHILA ===\n");

    if (total == 0) {
        printf("Nenhum item cadastrado.\n");
        return;
    }

    for (int i = 0; i < total; i++) {
        printf("%d. Nome: %s | Tipo: %s | Quantidade: %d\n", 
               i + 1, mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
    }
}

// --- Função de busca sequencial por nome ---
void buscarItem(Item mochila[], int total) {
    if (total == 0) {
        printf("\nA mochila está vazia.\n");
        return;
    }

    char nome[30];
    printf("\nDigite o nome do item que deseja buscar: ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0';

    int indice = buscarIndice(mochila, total, nome);

    if (indice != -1) {
        printf("\nItem encontrado:\n");
        printf("Nome: %s\nTipo: %s\nQuantidade: %d\n", 
               mochila[indice].nome, mochila[indice].tipo, mochila[indice].quantidade);
    } else {
        printf("\nItem não encontrado.\n");
    }
}

// --- Função auxiliar que retorna o índice do item ou -1 ---
int buscarIndice(Item mochila[], int total, char nome[]) {
    for (int i = 0; i < total; i++) {
        if (strcmp(mochila[i].nome, nome) == 0) {
            return i;
        }
    }
    return -1;
}
