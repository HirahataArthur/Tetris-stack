#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAMANHO_FILA 5

// Estrutura que representa uma peça
typedef struct {
    char nome; // Tipo da peça: 'I', 'O', 'T', 'L'
    int id;    // Identificador único
} Peca;

// Estrutura da fila circular
typedef struct {
    Peca fila[TAMANHO_FILA];
    int frente;
    int tras;
    int quantidade;
    int contador_id; // Para gerar IDs únicos
} FilaPecas;

// Gera uma nova peça com tipo aleatório e ID único
Peca gerarPeca(int id) {
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca nova;
    nova.nome = tipos[rand() % 4];
    nova.id = id;
    return nova;
}

// Inicializa a fila com 5 peças
void inicializarFila(FilaPecas *fp) {
    fp->frente = 0;
    fp->tras = 0;
    fp->quantidade = 0;
    fp->contador_id = 0;
    for (int i = 0; i < TAMANHO_FILA; i++) {
        fp->fila[fp->tras] = gerarPeca(fp->contador_id++);
        fp->tras = (fp->tras + 1) % TAMANHO_FILA;
        fp->quantidade++;
    }
}

// Remove a peça da frente da fila (dequeue)
void jogarPeca(FilaPecas *fp) {
    if (fp->quantidade == 0) {
        printf("Fila vazia. Nenhuma peça para jogar.\n");
        return;
    }
    printf("Jogou a peça [%c %d]\n", fp->fila[fp->frente].nome, fp->fila[fp->frente].id);
    fp->frente = (fp->frente + 1) % TAMANHO_FILA;
    fp->quantidade--;
}

// Insere nova peça ao final da fila (enqueue)
void inserirPeca(FilaPecas *fp) {
    if (fp->quantidade == TAMANHO_FILA) {
        printf("Fila cheia. Não é possível inserir nova peça.\n");
        return;
    }
    fp->fila[fp->tras] = gerarPeca(fp->contador_id++);
    fp->tras = (fp->tras + 1) % TAMANHO_FILA;
    fp->quantidade++;
    printf("Peça inserida com sucesso.\n");
}

// Exibe o estado atual da fila
void exibirFila(FilaPecas *fp) {
    printf("\nFila de peças:\n");
    int i = fp->frente;
    for (int count = 0; count < fp->quantidade; count++) {
        printf("[%c %d] ", fp->fila[i].nome, fp->fila[i].id);
        i = (i + 1) % TAMANHO_FILA;
    }
    printf("\n");
}

// Menu de opções
void menu() {
    printf("\nOpções de ação:\n");
    printf("Código\tAção\n");
    printf("1\tJogar peça (dequeue)\n");
    printf("2\tInserir nova peça (enqueue)\n");
    printf("0\tSair\n");
}

int main() {
    srand(time(NULL));
    FilaPecas fila;
    inicializarFila(&fila);

    int opcao;
    do {
        exibirFila(&fila);
        menu();
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                jogarPeca(&fila);
                break;
            case 2:
                inserirPeca(&fila);
                break;
            case 0:
                printf("Encerrando o jogo...\n");
                break;
            default:
                printf("Opção inválida. Tente novamente.\n");
        }
    } while (opcao != 0);

    return 0;
}

