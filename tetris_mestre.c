#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAMANHO_FILA 5
#define TAMANHO_PILHA 3

// Estrutura que representa uma peça
typedef struct {
    char nome; // Tipo da peça: 'I', 'O', 'T', 'L'
    int id;    // Identificador único
} Peca;

// Fila circular
typedef struct {
    Peca fila[TAMANHO_FILA];
    int frente;
    int tras;
    int quantidade;
} FilaPecas;

// Pilha linear
typedef struct {
    Peca pilha[TAMANHO_PILHA];
    int topo;
} PilhaReserva;

// Gera uma nova peça com tipo aleatório e ID único
Peca gerarPeca(int id) {
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca nova;
    nova.nome = tipos[rand() % 4];
    nova.id = id;
    return nova;
}

// Inicializa a fila com peças
void inicializarFila(FilaPecas *fp, int *contador_id) {
    fp->frente = 0;
    fp->tras = 0;
    fp->quantidade = 0;
    for (int i = 0; i < TAMANHO_FILA; i++) {
        fp->fila[fp->tras] = gerarPeca((*contador_id)++);
        fp->tras = (fp->tras + 1) % TAMANHO_FILA;
        fp->quantidade++;
    }
}

// Inicializa a pilha
void inicializarPilha(PilhaReserva *pr) {
    pr->topo = -1;
}

// Insere nova peça na fila após cada ação
void inserirNovaPeca(FilaPecas *fp, int *contador_id) {
    if (fp->quantidade == TAMANHO_FILA) {
        fp->frente = (fp->frente + 1) % TAMANHO_FILA;
        fp->quantidade--;
    }
    fp->fila[fp->tras] = gerarPeca((*contador_id)++);
    fp->tras = (fp->tras + 1) % TAMANHO_FILA;
    fp->quantidade++;
}

// Remove a peça da frente da fila (jogar)
void jogarPeca(FilaPecas *fp) {
    if (fp->quantidade == 0) {
        printf("Fila vazia. Nenhuma peça para jogar.\n");
        return;
    }
    printf("Jogou a peça [%c %d]\n", fp->fila[fp->frente].nome, fp->fila[fp->frente].id);
    fp->frente = (fp->frente + 1) % TAMANHO_FILA;
    fp->quantidade--;
}

// Move peça da fila para a pilha (reservar)
void reservarPeca(FilaPecas *fp, PilhaReserva *pr) {
    if (fp->quantidade == 0) {
        printf("Fila vazia. Nenhuma peça para reservar.\n");
        return;
    }
    if (pr->topo == TAMANHO_PILHA - 1) {
        printf("Pilha cheia. Não é possível reservar mais peças.\n");
        return;
    }
    pr->pilha[++pr->topo] = fp->fila[fp->frente];
    printf("Reservou a peça [%c %d]\n", fp->fila[fp->frente].nome, fp->fila[fp->frente].id);
    fp->frente = (fp->frente + 1) % TAMANHO_FILA;
    fp->quantidade--;
}

// Remove peça do topo da pilha (usar reserva)
void usarPecaReservada(PilhaReserva *pr) {
    if (pr->topo == -1) {
        printf("Pilha vazia. Nenhuma peça reservada para usar.\n");
        return;
    }
    printf("Usou a peça reservada [%c %d]\n", pr->pilha[pr->topo].nome, pr->pilha[pr->topo].id);
    pr->topo--;
}

// Troca peça da frente da fila com o topo da pilha
void trocarPeçaAtual(FilaPecas *fp, PilhaReserva *pr) {
    if (fp->quantidade == 0 || pr->topo == -1) {
        printf("Não é possível realizar a troca. Verifique se há peças disponíveis.\n");
        return;
    }
    Peca temp = fp->fila[fp->frente];
    fp->fila[fp->frente] = pr->pilha[pr->topo];
    pr->pilha[pr->topo] = temp;
    printf("Troca realizada entre a peça da frente da fila e o topo da pilha.\n");
}

// Troca múltipla entre os 3 primeiros da fila e os 3 da pilha
void trocaMultipla(FilaPecas *fp, PilhaReserva *pr) {
    if (fp->quantidade < 3 || pr->topo < 2) {
        printf("Não há peças suficientes para troca múltipla.\n");
        return;
    }
    for (int i = 0; i < 3; i++) {
        int posFila = (fp->frente + i) % TAMANHO_FILA;
        Peca temp = fp->fila[posFila];
        fp->fila[posFila] = pr->pilha[pr->topo - i];
        pr->pilha[pr->topo - i] = temp;
    }
    printf("Troca realizada entre os 3 primeiros da fila e as 3 peças da pilha.\n");
}

// Exibe o estado atual da fila e da pilha
void exibirEstado(FilaPecas *fp, PilhaReserva *pr) {
    printf("\nEstado atual:\n");
    printf("Fila de peças\t");
    int i = fp->frente;
    for (int count = 0; count < fp->quantidade; count++) {
        printf("[%c %d] ", fp->fila[i].nome, fp->fila[i].id);
        i = (i + 1) % TAMANHO_FILA;
    }
    printf("\nPilha de reserva\t(Topo -> base): ");
    for (int j = pr->topo; j >= 0; j--) {
        printf("[%c %d] ", pr->pilha[j].nome, pr->pilha[j].id);
    }
    printf("\n");
}

// Menu de opções
void menu() {
    printf("\nOpções disponíveis:\n");
    printf("Código\tAção\n");
    printf("1\tJogar peça da frente da fila\n");
    printf("2\tEnviar peça da fila para a pilha de reserva\n");
    printf("3\tUsar peça da pilha de reserva\n");
    printf("4\tTrocar peça da frente da fila com o topo da pilha\n");
    printf("5\tTrocar os 3 primeiros da fila com as 3 peças da pilha\n");
    printf("0\tSair\n");
    printf("Opção escolhida: ");
}

int main() {
    srand(time(NULL));
    FilaPecas fila;
    PilhaReserva pilha;
    int contador_id = 0;
    int opcao;

    inicializarFila(&fila, &contador_id);
    inicializarPilha(&pilha);

    do {
        exibirEstado(&fila, &pilha);
        menu();
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                jogarPeca(&fila);
                inserirNovaPeca(&fila, &contador_id);
                break;
            case 2:
                reservarPeca(&fila, &pilha);
                inserirNovaPeca(&fila, &contador_id);
                break;
            case 3:
                usarPecaReservada(&pilha);
                inserirNovaPeca(&fila, &contador_id);
                break;
            case 4:
                trocarPeçaAtual(&fila, &pilha);
                break;
            case 5:
                trocaMultipla(&fila, &pilha);
                break;
            case 0:
                printf("Encerrando o programa...\n");
                break;
            default:
                printf("Opção inválida. Tente novamente.\n");
        }
    } while (opcao != 0);

    return 0;
}
