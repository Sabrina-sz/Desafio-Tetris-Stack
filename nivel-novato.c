#include <stdio.h>
#include <stdlib.h>
#include <time.h> // Para geração de peças aleatórias

// Define o tamanho fixo da fila de peças futuras
#define TAMANHO_FILA 5

// --- Definição das Estruturas de Dados ---

/**
 * @struct Peca
 * @brief Representa uma única peça do jogo.
 *
 * Contém o tipo (nome) da peça e um identificador único.
 */
typedef struct {
    char nome; // Tipo da peça (ex: 'I', 'O', 'T', 'L')
    int id;    // Identificador único da peça
} Peca;

/**
 * @struct FilaDePecas
 * @brief Implementação de uma fila circular para as peças.
 *
 * Armazena as peças em um array e controla a frente, o fim e
 * o número de elementos atuais.
 */
typedef struct {
    Peca pecas[TAMANHO_FILA]; // Array fixo para armazenar as peças
    int frente;               // Índice do primeiro elemento (para remoção)
    int tras;                 // Índice do último elemento (para inserção)
    int contador;             // Número atual de peças na fila
} FilaDePecas;

// --- Protótipos das Funções ---

// Funções de Geração
Peca gerarPeca();

// Funções de Gerenciamento da Fila
void inicializarFila(FilaDePecas *fila);
void jogarPeca(FilaDePecas *fila);         // Dequeue
void inserirNovaPeca(FilaDePecas *fila); // Enqueue

// Funções de Interface/Exibição
void exibirFila(FilaDePecas *fila);
void exibirMenu();

// --- Função Principal (main) ---

int main() {
    // Inicializa o gerador de números aleatórios
    srand(time(NULL));

    FilaDePecas filaDePecasFuturas;
    int opcao;

    // 1. Inicializa a fila e a preenche com o número inicial de peças
    printf("Iniciando o sistema de controle de peças do Tetris Stack...\n");
    inicializarFila(&filaDePecasFuturas);

    do {
        // 2. Exibe o estado atual da fila
        printf("\n--- ESTADO ATUAL DA FILA ---\n");
        printf("Fila de peças: ");
        exibirFila(&filaDePecasFuturas);
        printf("\n");

        // 3. Exibe o menu de opções
        exibirMenu();

        // 4. Lê a ação do jogador
        printf("Escolha sua ação: ");
        scanf("%d", &opcao);

        // 5. Processa a ação
        switch (opcao) {
            case 1: // Jogar peça (dequeue)
                jogarPeca(&filaDePecasFuturas);
                break;
            case 2: // Inserir nova peça (enqueue)
                inserirNovaPeca(&filaDePecasFuturas);
                break;
            case 0: // Sair
                printf("\nEncerrando sistema de controle de peças. Até mais!\n");
                break;
            default:
                printf("\nOpção inválida! Por favor, escolha 1, 2 ou 0.\n");
        }

    } while (opcao != 0);

    return 0;
}

// --- Implementação das Funções ---

/**
 * @brief Gera uma nova peça automaticamente.
 * @return Uma nova estrutura Peca.
 *
 * Utiliza um contador estático para garantir que o 'id' seja sempre único
 * durante a execução do programa.
 * O 'nome' (tipo) é selecionado aleatoriamente da lista definida.
 */
Peca gerarPeca() {
    // Contador estático mantém seu valor entre as chamadas da função
    static int id_contador = 0;
    
    Peca novaPeca;
    char tiposDePeca[] = {'I', 'O', 'T', 'L'}; // Conforme requisitos
    int indiceAleatorio = rand() % 4; // Gera um número entre 0 e 3

    novaPeca.nome = tiposDePeca[indiceAleatorio];
    novaPeca.id = id_contador; // Atribui o ID único

    id_contador++; // Incrementa o ID para a próxima peça
    
    return novaPeca;
}

/**
 * @brief Prepara a fila para uso (estado inicial).
 * @param fila Ponteiro para a FilaDePecas a ser inicializada.
 *
 * Define os índices de controle e preenche a fila com o número
 * fixo de peças iniciais (TAMANHO_FILA).
 */
void inicializarFila(FilaDePecas *fila) {
    fila->frente = 0;
    fila->tras = -1;
    fila->contador = 0;

    // Preenche a fila com as peças iniciais (requisito)
    printf("Gerando %d peças iniciais...\n", TAMANHO_FILA);
    for (int i = 0; i < TAMANHO_FILA; i++) {
        // Usa a lógica interna de 'enqueue' para preencher
        Peca p = gerarPeca();
        fila->tras = (fila->tras + 1) % TAMANHO_FILA;
        fila->pecas[fila->tras] = p;
        fila->contador++;
    }
}

/**
 * @brief Exibe o estado atual da fila de forma clara.
 * @param fila Ponteiro para a fila a ser exibida.
 *
 * Percorre a fila circular da 'frente' até a 'trás' e imprime
 * cada peça no formato [nome id].
 */
void exibirFila(FilaDePecas *fila) {
    if (fila->contador == 0) {
        printf("[Fila Vazia]");
        return;
    }

    // Para percorrer a fila circular, começamos na 'frente'
    // e iteramos 'contador' vezes
    int indiceAtual = fila->frente;
    
    for (int i = 0; i < fila->contador; i++) {
        // Pega a peça no índice atual
        Peca p = fila->pecas[indiceAtual];
        printf("[%c %d] ", p.nome, p.id);
        
        // Move o índice para o próximo item (circularmente)
        indiceAtual = (indiceAtual + 1) % TAMANHO_FILA;
    }
}

/**
 * @brief Exibe o menu de ações disponíveis para o jogador.
 */
void exibirMenu() {
    printf("Opções de ação:\n");
    printf("Código | Ação\n");
    printf("-------|-------------------------\n");
    printf("   1   | Jogar peça (dequeue)\n");
    printf("   2   | Inserir nova peça (enqueue)\n");
    printf("   0   | Sair\n");
}

/**
 * @brief Remove a peça da frente da fila (dequeue).
 * @param fila Ponteiro para a fila de onde a peça será removida.
 *
 * Simula a ação de "jogar" uma peça.
 */
void jogarPeca(FilaDePecas *fila) {
    // Verifica se a fila está vazia
    if (fila->contador == 0) {
        printf("\n[ERRO] A fila de peças está vazia! Não é possível jogar.\n");
        return;
    }

    // Pega a peça da frente (apenas para exibir qual foi jogada)
    Peca pecaJogada = fila->pecas[fila->frente];

    // Atualiza o índice da 'frente' (circularmente)
    fila->frente = (fila->frente + 1) % TAMANHO_FILA;
    
    // Decrementa o número de peças
    fila->contador--;

    printf("\n[AÇÃO] Peça [%c %d] foi jogada e removida da fila.\n", pecaJogada.nome, pecaJogada.id);
}

/**
 * @brief Insere uma nova peça no final da fila (enqueue).
 * @param fila Ponteiro para a fila onde a peça será inserida.
 *
 * Gera uma nova peça e a adiciona, se houver espaço.
 */
void inserirNovaPeca(FilaDePecas *fila) {
    // Verifica se a fila está cheia
    if (fila->contador == TAMANHO_FILA) {
        printf("\n[ERRO] A fila de peças está cheia! Jogue uma peça antes de inserir.\n");
        return;
    }

    // Gera a nova peça
    Peca novaPeca = gerarPeca();

    // Atualiza o índice 'tras' (circularmente)
    fila->tras = (fila->tras + 1) % TAMANHO_FILA;
    
    // Adiciona a nova peça na posição 'tras'
    fila->pecas[fila->tras] = novaPeca;
    
    // Incrementa o número de peças
    fila->contador++;

    printf("\n[AÇÃO] Nova peça [%c %d] gerada e adicionada ao final da fila.\n", novaPeca.nome, novaPeca.id);
}