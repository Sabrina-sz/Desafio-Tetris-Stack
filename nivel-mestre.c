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
void acaoTrocarFrenteTopo(FilaDePecas *fila, PilhaDeReserva *pilha); // NOVO
void acaoTrocaMultipla(FilaDePecas *fila, PilhaDeReserva *pilha);   // NOVO

// --- Função Principal (main) ---

int main() {
    // Inicializa o gerador de números aleatórios
    srand(time(NULL));

    FilaDePecas filaFuturas;
    PilhaDeReserva pilhaReserva;
    int opcao;

    // 1. Configuração inicial
    printf("Iniciando sistema Tetris Stack (Nível Avançado)...\n");
    inicializarFila(&filaFuturas);
    inicializarPilha(&pilhaReserva);

    // Loop principal do jogo/simulação
    do {
        // 2. Exibe o estado atual
        exibirEstadoAtual(&filaFuturas, &pilhaReserva);
        
        // 3. Exibe o menu
        exibirMenu();
        
        // 4. Lê a ação
        printf("Opção escolhida: ");
        scanf("%d", &opcao);

        // 5. Processa a ação
        switch (opcao) {
            case 1: // Jogar peça
                acaoJogarPeca(&filaFuturas);
                break;
            case 2: // Enviar para reserva
                acaoReservarPeca(&filaFuturas, &pilhaReserva);
                break;
            case 3: // Usar da reserva
                acaoUsarPecaReservada(&pilhaReserva);
                break;
            case 4: // Troca simples
                acaoTrocarFrenteTopo(&filaFuturas, &pilhaReserva);
                break;
            case 5: // Troca múltipla
                acaoTrocaMultipla(&filaFuturas, &pilhaReserva);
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
    static int id_contador = 0; // Contador estático garante ID único
    Peca novaPeca;
    char tiposDePeca[] = {'I