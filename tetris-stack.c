#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5

typedef struct {
    char nome; 
    int id;    
} Peca;

typedef struct {
    Peca itens[TAM_FILA];
    int inicio;
    int fim;
    int quantidade;
} Fila;

void inicializarFila(Fila *fila, int *proximoId);
int filaCheia(Fila *fila);
int filaVazia(Fila *fila);
Peca gerarPeca(int *proximoId);
int enfileirar(Fila *fila, Peca p);
int desenfileirar(Fila *fila, Peca *p);
void exibirFila(Fila *fila);

int main() {
    Fila fila;
    int proximoId = 0;
    int opcao;
    Peca peca;

    srand(time(NULL));

    inicializarFila(&fila, &proximoId);

    do {
        printf("\n=== Tetris Stack - Fila de Pecas Futuras ===\n");
        printf("1 - Jogar peca (dequeue)\n");
        printf("2 - Inserir nova peca (enqueue)\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                if (desenfileirar(&fila, &peca)) {
                    printf("\nPeca jogada: [%c %d]\n", peca.nome, peca.id);
                } else {
                    printf("\nFila vazia! Nao ha peca para jogar.\n");
                }
                exibirFila(&fila);
                break;

            case 2: {
                Peca nova = gerarPeca(&proximoId);
                if (enfileirar(&fila, nova)) {
                    printf("\nNova peca inserida: [%c %d]\n", nova.nome, nova.id);
                } else {
                    printf("\nFila cheia! Nao e possivel inserir nova peca.\n");
                }
                exibirFila(&fila);
                break;
            }

            case 0:
                printf("\nEncerrando simulacao da fila de pecas...\n");
                break;

            default:
                printf("\nOpcao invalida. Tente novamente.\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}

void inicializarFila(Fila *fila, int *proximoId) {
    int i;
    fila->inicio = 0;
    fila->fim = 0;
    fila->quantidade = 0;

    for (i = 0; i < TAM_FILA; i++) {
        Peca p = gerarPeca(proximoId);
        enfileirar(fila, p);
    }

    printf("\nFila inicial de pecas:\n");
    exibirFila(fila);
}

int filaCheia(Fila *fila) {
    return fila->quantidade == TAM_FILA;
}

int filaVazia(Fila *fila) {
    return fila->quantidade == 0;
}

Peca gerarPeca(int *proximoId) {
    Peca p;
    char tipos[] = {'I', 'O', 'T', 'L'};
    int indice = rand() % 4;
    p.nome = tipos[indice];
    p.id = *proximoId;
    (*proximoId)++;
    return p;
}

int enfileirar(Fila *fila, Peca p) {
    if (filaCheia(fila)) {
        return 0;
    }

    fila->itens[fila->fim] = p;
    fila->fim = (fila->fim + 1) % TAM_FILA;
    fila->quantidade++;

    return 1;
}

int desenfileirar(Fila *fila, Peca *p) {
    if (filaVazia(fila)) {
        return 0;
    }

    *p = fila->itens[fila->inicio];
    fila->inicio = (fila->inicio + 1) % TAM_FILA;
    fila->quantidade--;

    return 1;
}

void exibirFila(Fila *fila) {
    int i, idx;

    if (filaVazia(fila)) {
        printf("\nFila de pecas:\n");
        printf("(vazia)\n");
        return;
    }

    printf("\nFila de pecas:\n");
    for (i = 0; i < fila->quantidade; i++) {
        idx = (fila->inicio + i) % TAM_FILA;
        printf("[%c %d] ", fila->itens[idx].nome, fila->itens[idx].id);
    }
    printf("\n");
}
