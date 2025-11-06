#include <stdio.h>
#include <stdlib.h>
#include <time.h> // Para geração de peças aleatórias

// --- Definição de Constantes ---
#define TAMANHO_FILA 5  // Capacidade da fila de peças futuras
#define TAMANHO_PILHA 3 // Capacidade da pilha de peças reservadas

// --- Definição das Estruturas de Dados ---

/**
 * @struct Peca
 * @brief Representa uma única peça do jogo (Tetrimino).
 */
typedef struct {
    char nome; // Tipo da peça ('I', 'O', 'T', 'L')
    int id;    // Identificador único
} Peca;

/**
 * @struct FilaDePecas
 * @brief Implementação de uma Fila Circular.
 */
typedef struct {
    Peca pecas[TAMANHO_FILA];
    int frente;   // Índice do primeiro elemento (para remoção)
    int tras;     // Índice do último elemento (para inserção)
    int contador; // Número atual de peças
} FilaDePecas;

/**
 * @struct PilhaDeReserva
 * @brief Implementação de uma Pilha (Stack).
 */
typedef struct {
    Peca pecas[TAMANHO_PILHA];
    int topo; // Índice do elemento no topo (-1 se vazia)
} PilhaDeReserva;

// --- Protótipos de Funções ---

// Geração de Peças
Peca gerarPeca();

// Funções da Fila (Queue)
void inicializarFila(FilaDePecas *fila);
void enqueue(FilaDePecas *fila, Peca p);
Peca dequeue(FilaDePecas *fila);
int filaEstaVazia(FilaDePecas *fila);
int filaEstaCheia(FilaDePecas *fila);

// Funções da Pilha (Stack)
void inicializarPilha(PilhaDeReserva *pilha);
void push(PilhaDeReserva *pilha, Peca p);
Peca pop(PilhaDeReserva *pilha);
int pilhaEstaVazia(PilhaDeReserva *pilha);
int pilhaEstaCheia(PilhaDeReserva *pilha);

// Funções de Interface / Exibição
void exibirFila(FilaDePecas *fila);
void exibirPilha(PilhaDeReserva *pilha);
void exibirEstadoAtual(FilaDePecas *fila, PilhaDeReserva *pilha);
void exibirMenu();

// Funções de Ação do Jogo
void acaoJogarPeca(FilaDePecas *fila);
void acaoReservarPeca(FilaDePecas *fila, PilhaDeReserva *pilha);
void acaoUsarPecaReservada(PilhaDeReserva *pilha);

// --- Função Principal (main) ---

int main() {
    // Inicializa o gerador de números aleatórios
    srand(time(NULL));

    FilaDePecas filaFuturas;
    PilhaDeReserva pilhaReserva;
    int opcao;

    // 1. Configuração inicial
    printf("Iniciando sistema Tetris Stack (Fila + Pilha)...\n");
    inicializarFila(&filaFuturas);
    inicializarPilha(&pilhaReserva);

    // Loop principal do jogo/simulação
    do {
        // 2. Exibe o estado atual
        exibirEstadoAtual(&filaFuturas, &pilhaReserva);
        
        // 3. Exibe o menu
        exibirMenu();
        
        // 4. Lê a ação
        printf("Opção: ");
        scanf("%d", &opcao);

        // 5. Processa a ação
        switch (opcao) {
            case 1: // Jogar peça
                acaoJogarPeca(&filaFuturas);
                break;
            case 2: // Reservar peça
                acaoReservarPeca(&filaFuturas, &pilhaReserva);
                break;
            case 3: // Usar peça reservada
                acaoUsarPecaReservada(&pilhaReserva);
                break;
            case 0: // Sair
                printf("\nEncerrando simulação. ByteBros agradece!\n");
                break;
            default:
                printf("\n[ERRO] Opção inválida! Tente novamente.\n");
        }

    } while (opcao != 0);

    return 0;
}

// --- Implementação das Funções de Geração ---

/**
 * @brief Gera uma nova peça com ID único e tipo aleatório.
 */
Peca gerarPeca() {
    // Contador estático garante ID único durante a execução
    static int id_contador = 0;
    
    Peca novaPeca;
    char tiposDePeca[] = {'I', 'O', 'T', 'L'};
    int indiceAleatorio = rand() % 4; // 0 a 3

    novaPeca.nome = tiposDePeca[indiceAleatorio];
    novaPeca.id = id_contador++;
    
    return novaPeca;
}

// --- Implementação das Funções de Fila ---

/**
 * @brief Prepara a fila e a preenche com peças iniciais.
 */
void inicializarFila(FilaDePecas *fila) {
    fila->frente = 0;
    fila->tras = -1;
    fila->contador = 0;

    // Preenche a fila conforme requisito (começa cheia)
    for (int i = 0; i < TAMANHO_FILA; i++) {
        enqueue(fila, gerarPeca());
    }
}

/**
 * @brief Adiciona uma peça ao final da fila (enqueue).
 */
void enqueue(FilaDePecas *fila, Peca p) {
    if (filaEstaCheia(fila)) {
        // Isso não deve acontecer na lógica deste jogo,
        // mas é uma boa prática de robustez.
        printf("[DEBUG_ERRO] Fila cheia tentou enqueue!\n");
        return;
    }
    fila->tras = (fila->tras + 1) % TAMANHO_FILA;
    fila->pecas[fila->tras] = p;
    fila->contador++;
}

/**
 * @brief Remove e retorna a peça da frente da fila (dequeue).
 */
Peca dequeue(FilaDePecas *fila) {
    if (filaEstaVazia(fila)) {
        // Retorna uma "Peça Nula" ou de erro
        return (Peca){'?', -1};
    }
    Peca p = fila->pecas[fila->frente];
    fila->frente = (fila->frente + 1) % TAMANHO_FILA;
    fila->contador--;
    return p;
}

int filaEstaVazia(FilaDePecas *fila) {
    return fila->contador == 0;
}

int filaEstaCheia(FilaDePecas *fila) {
    return fila->contador == TAMANHO_FILA;
}

// --- Implementação das Funções de Pilha ---

/**
 * @brief Prepara a pilha para uso (estado inicial vazio).
 */
void inicializarPilha(PilhaDeReserva *pilha) {
    pilha->topo = -1; // -1 indica que a pilha está vazia
}

/**
 * @brief Adiciona uma peça ao topo da pilha (push).
 */
void push(PilhaDeReserva *pilha, Peca p) {
    if (pilhaEstaCheia(pilha)) {
        printf("[DEBUG_ERRO] Pilha cheia tentou push!\n");
        return;
    }
    pilha->topo++; // Move o indicador do topo
    pilha->pecas[pilha->topo] = p; // Insere a peça
}

/**
 * @brief Remove e retorna a peça do topo da pilha (pop).
 */
Peca pop(PilhaDeReserva *pilha) {
    if (pilhaEstaVazia(pilha)) {
        return (Peca){'?', -1};
    }
    Peca p = pilha->pecas[pilha->topo];
    pilha->topo--; // Move o indicador do topo para baixo
    return p;
}

int pilhaEstaVazia(PilhaDeReserva *pilha) {
    return pilha->topo == -1;
}

int pilhaEstaCheia(PilhaDeReserva *pilha) {
    // O topo é um índice (0 a N-1), então está cheia em TAMANHO_PILHA - 1
    return pilha->topo == TAMANHO_PILHA - 1;
}

// --- Implementação das Funções de Interface ---

/**
 * @brief Exibe o estado formatado da fila circular.
 */
void exibirFila(FilaDePecas *fila) {
    if (filaEstaVazia(fila)) {
        printf("[Fila Vazia]");
        return;
    }
    
    int indiceAtual = fila->frente;
    for (int i = 0; i < fila->contador; i++) {
        Peca p = fila->pecas[indiceAtual];
        printf("[%c %d] ", p.nome, p.id);
        indiceAtual = (indiceAtual + 1) % TAMANHO_FILA;
    }
}

/**
 * @brief Exibe o estado formatado da pilha (Topo -> Base).
 */
void exibirPilha(PilhaDeReserva *pilha) {
    if (pilhaEstaVazia(pilha)) {
        printf("[Vazia]");
        return;
    }

    // Itera do topo (índice maior) para a base (índice 0)
    for (int i = pilha->topo; i >= 0; i--) {
        Peca p = pilha->pecas[i];
        printf("[%c %d] ", p.nome, p.id);
    }
}

/**
 * @brief Exibe o status consolidado do jogo.
 */
void exibirEstadoAtual(FilaDePecas *fila, PilhaDeReserva *pilha) {
    printf("\nEstado atual:\n");
    
    // Alinhamento visual usando tabs ou espaços
    printf("Fila de peças:\t\t");
    exibirFila(fila);
    
    printf("\nPilha de reserva (Topo -> Base): ");
    exibirPilha(pilha);
    
    printf("\n");
}

/**
 * @brief Exibe o menu de opções.
 */
void exibirMenu() {
    printf("\nOpções de Ação:\n");
    printf("Código | Ação\n");
    printf("-------|-----------------------\n");
    printf("   1   | Jogar peça\n");
    printf("   2   | Reservar peça\n");
    printf("   3   | Usar peça reservada\n");
    printf("   0   | Sair\n");
}

// --- Implementação das Ações de Jogo ---

/**
 * @brief Ação 1: Remove da fila (e a fila se reabastece).
 */
void acaoJogarPeca(FilaDePecas *fila) {
    // Na nossa lógica, a fila nunca estará vazia,
    // mas verificamos por segurança.
    if (filaEstaVazia(fila)) {
        printf("\n[ERRO] A fila está vazia! (Isso não deveria acontecer)\n");
        return;
    }

    // 1. Remove da frente (Dequeue)
    Peca pecaJogada = dequeue(fila);
    printf("\n[AÇÃO] Peça [%c %d] foi jogada.", pecaJogada.nome, pecaJogada.id);

    // 2. Reabastece a fila (Enqueue)
    Peca novaPeca = gerarPeca();
    enqueue(fila, novaPeca);
    printf(" Nova peça [%c %d] entrou na fila.\n", novaPeca.nome, novaPeca.id);
}

/**
 * @brief Ação 2: Move da fila para a pilha (e a fila se reabastece).
 */
void acaoReservarPeca(FilaDePecas *fila, PilhaDeReserva *pilha) {
    // 1. Verifica se a Pilha de Reserva tem espaço
    if (pilhaEstaCheia(pilha)) {
        printf("\n[ERRO] Pilha de reserva está cheia! Use uma peça antes de reservar.\n");
        return;
    }

    // 2. Verifica se a fila tem peças (segurança)
    if (filaEstaVazia(fila)) {
        printf("\n[ERRO] A fila está vazia!\n");
        return;
    }

    // 3. Move a peça (Dequeue da Fila, Push para Pilha)
    Peca pecaReservada = dequeue(fila);
    push(pilha, pecaReservada);
    printf("\n[AÇÃO] Peça [%c %d] movida da fila para a reserva.", pecaReservada.nome, pecaReservada.id);

    // 4. Reabastece a fila (Enqueue)
    Peca novaPeca = gerarPeca();
    enqueue(fila, novaPeca);
    printf(" Nova peça [%c %d] entrou na fila.\n", novaPeca.nome, novaPeca.id);
}

/**
 * @brief Ação 3: Remove da pilha (não afeta a fila).
 */
void acaoUsarPecaReservada(PilhaDeReserva *pilha) {
    // 1. Verifica se a Pilha tem peças
    if (pilhaEstaVazia(pilha)) {
        printf("\n[ERRO] Pilha de reserva está vazia! Não há peça para usar.\n");
        return;
    }

    // 2. Remove da pilha (Pop)
    Peca pecaUsada = pop(pilha);
    printf("\n[AÇÃO] Peça reservada [%c %d] foi usada e removida da pilha.\n", pecaUsada.nome, pecaUsada.id);
}