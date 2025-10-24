/*
 *#include <stdio.h>
#include <stdlib.h> // Para malloc, free, rand, srand, qsort
#include <string.h> // Para strcpy, strcmp
#include <time.h>   // Para srand(time(NULL))

// --- NÍVEL 1: ESTRUTURA DE DADOS (NOVATO) ---

#define TOTAL_TERRITORIOS 16
#define AMERICA_SUL_COUNT 4
#define ASIA_COUNT 12

// Struct para representar cada território
typedef struct {
    char nome[50];
    char cor[20]; // Cor do jogador que domina (ex: "Azul", "Vermelho")
    int tropas;
} Territorio;

/**
 * @brief Inicializa o mapa do jogo (América do Sul e Ásia).
 * Esta função cadastra os dados iniciais nos structs.
 * @param mapa Ponteiro para o vetor de territórios.
 * @param tam Tamanho do vetor.
 */
void inicializarMapa(Territorio *mapa, int tam) {
    if (tam < TOTAL_TERRITORIOS) return;

    // Nomes dos territórios
    const char *nomes[TOTAL_TERRITORIOS] = {
        // América do Sul (Índices 0-3)
        "Brasil", "Argentina", "Peru", "Venezuela",
        // Ásia (Índices 4-15)
        "Oriente Medio", "India", "China", "Japao",
        "Siberia", "Aral", "Omsk", "Dudinka",
        "Mongolia", "Tchita", "Vladivostok", "Kamtchatka"
    };

    printf("Inicializando mapa...\n");
    for (int i = 0; i < TOTAL_TERRITORIOS; i++) {
        strcpy(mapa[i].nome, nomes[i]);
        mapa[i].tropas = (rand() % 5) + 2; // Tropas iniciais aleatórias (2 a 6)

        // Define donos iniciais (Jogador "Azul" na Am. Sul, "Vermelho" na Ásia)
        if (i < AMERICA_SUL_COUNT) {
            strcpy(mapa[i].cor, "Azul");
        } else {
            strcpy(mapa[i].cor, "Vermelho");
        }
    }
    printf("Mapa inicializado com %d territorios!\n\n", TOTAL_TERRITORIOS);
}

/**
 * @brief Exibe o estado atual de todos os territórios no mapa.
 * @param mapa Ponteiro para o vetor de territórios.
 * @param tam Tamanho do vetor.
 */
void exibirMapa(Territorio *mapa, int tam) {
    printf("--- ESTADO ATUAL DO MAPA ---\n");
    for (int i = 0; i < tam; i++) {
        printf("[%02d] %-15s | Cor: %-10s | Tropas: %d\n",
               i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
    printf("------------------------------\n\n");
}


// --- NÍVEL 2: LÓGICA DE ATAQUE (AVENTUREIRO) ---

// Função auxiliar para qsort (ordenação decrescente)
int compararDados(const void *a, const void *b) {
    return (*(int*)b - *(int*)a);
}

// Função auxiliar para simular rolagem de 1 dado
int rolarDado() {
    return (rand() % 6) + 1;
}

/**
 * @brief Simula um ataque entre dois territórios.
 * Utiliza alocação dinâmica (calloc/free) para os dados.
 * Utiliza ponteiros (passagem por referência) para modificar os territórios.
 *
 * @param atacante Ponteiro para o struct do território atacante.
 * @param defensor Ponteiro para o struct do território defensor.
 */
void atacar(Territorio *atacante, Territorio *defensor) {
    printf(">>> ATAQUE: %s (%d tropas) ataca %s (%d tropas) <<<\n",
           atacante->nome, atacante->tropas, defensor->nome, defensor->tropas);

    // 1. Validar se o ataque é possível
    if (atacante->tropas <= 1) {
        printf("Ataque falhou: %s precisa de mais de 1 tropa para atacar.\n\n", atacante->nome);
        return;
    }
    if (strcmp(atacante->cor, defensor->cor) == 0) {
        printf("Ataque falhou: Nao pode atacar seu proprio territorio.\n\n");
        return;
    }

    // 2. Determinar número de dados
    int dadosAtaqueNum = (atacante->tropas > 3) ? 3 : (atacante->tropas - 1);
    int dadosDefesaNum = (defensor->tropas >= 2) ? 2 : 1;

    // 3. Alocação dinâmica para os dados (REQUISITO NÍVEL 2)
    // Usando calloc para inicializar a memória com zeros (boa prática)
    int *dadosAtaque = (int*)calloc(dadosAtaqueNum, sizeof(int));
    int *dadosDefesa = (int*)calloc(dadosDefesaNum, sizeof(int));

    if (dadosAtaque == NULL || dadosDefesa == NULL) {
        printf("Erro critico: Falha na alocacao de memoria para os dados!\n");
        // Libera o que pode ter sido alocado
        if (dadosAtaque) free(dadosAtaque);
        if (dadosDefesa) free(dadosDefesa);
        return;
    }

    // 4. Rolar e ordenar os dados
    printf("Atacante rola %d dados: ", dadosAtaqueNum);
    for (int i = 0; i < dadosAtaqueNum; i++) {
        dadosAtaque[i] = rolarDado();
        printf("%d ", dadosAtaque[i]);
    }
    qsort(dadosAtaque, dadosAtaqueNum, sizeof(int), compararDados); // Ordena decrescente

    printf("\nDefensor rola %d dados: ", dadosDefesaNum);
    for (int i = 0; i < dadosDefesaNum; i++) {
        dadosDefesa[i] = rolarDado();
        printf("%d ", dadosDefesa[i]);
    }
    qsort(dadosDefesa, dadosDefesaNum, sizeof(int), compararDados); // Ordena decrescente
    printf("\n");

    // 5. Comparar dados e resolver batalha
    int rounds = (dadosAtaqueNum < dadosDefesaNum) ? dadosAtaqueNum : dadosDefesaNum;
    int perdasAtaque = 0;
    int perdasDefesa = 0;

    for (int i = 0; i < rounds; i++) {
        if (dadosAtaque[i] > dadosDefesa[i]) {
            perdasDefesa++;
            printf("Batalha %d: %d (A) > %d (D) | Defensor perde 1 tropa.\n", i + 1, dadosAtaque[i], dadosDefesa[i]);
        } else {
            perdasAtaque++;
            printf("Batalha %d: %d (A) <= %d (D) | Atacante perde 1 tropa.\n", i + 1, dadosAtaque[i], dadosDefesa[i]);
        }
    }

    // 6. Atualizar tropas (usando ponteiros para alterar os originais)
    atacante->tropas -= perdasAtaque;
    defensor->tropas -= perdasDefesa;

    printf("Resultado: %s fica com %d tropas. %s fica com %d tropas.\n",
           atacante->nome, atacante->tropas, defensor->nome, defensor->tropas);

    // 7. Verificar conquista
    if (defensor->tropas <= 0) {
        printf("\n*** CONQUISTA! %s dominou %s! ***\n", atacante->nome, defensor->nome);
        strcpy(defensor->cor, atacante->cor); // Muda a cor (dono)

        // Move o mínimo de tropas (o número de dados que atacou)
        // O atacante deve sempre deixar 1 tropa para trás.
        int tropasParaMover = dadosAtaqueNum;
        if (atacante->tropas <= tropasParaMover) {
            tropasParaMover = atacante->tropas - 1; // Move tudo menos 1
        }
        
        defensor->tropas = tropasParaMover;
        atacante->tropas -= tropasParaMover;

        printf("%s moveu %d tropas para %s.\n", atacante->nome, tropasParaMover, defensor->nome);
        printf("Novos saldos: %s (%d), %s (%d)\n",
               atacante->nome, atacante->tropas, defensor->nome, defensor->tropas);
    }

    // 8. Liberar memória alocada dinamicamente (REQUISITO NÍVEL 2)
    free(dadosAtaque);
    free(dadosDefesa);
    printf("------------------------------\n\n");
}


// --- NÍVEL 3: MISSÕES E CONDIÇÃO DE VITÓRIA (MESTRE) ---

// Ponteiro de função: Define um "tipo" para uma função que verifica a vitória
// Recebe o mapa, o tamanho, e a cor do jogador, e retorna 1 (vitória) ou 0 (não)
typedef int (*VerificadorMissao)(Territorio *, int, const char *);

// Struct para a Missão (utiliza ponteiro de função)
typedef struct {
    char *descricao; // Descrição (alocada dinamicamente)
    VerificadorMissao condicaoVitoria; // Ponteiro para a função de verificação
} Missao;

/**
 * @brief Função que implementa a lógica da missão "Conquistar Ásia e América do Sul".
 * @param mapa Ponteiro para o vetor de territórios.
 * @param tam Tamanho do vetor.
 * @param corJogador String da cor do jogador (ex: "Azul").
 * @return 1 se a missão foi concluída, 0 caso contrário.
 */
int verificarVitoria_Asia_AmS(Territorio *mapa, int tam, const char *corJogador) {
    // 1. Verifica América do Sul (Índices 0 a AMERICA_SUL_COUNT - 1)
    for (int i = 0; i < AMERICA_SUL_COUNT; i++) {
        if (strcmp(mapa[i].cor, corJogador) != 0) {
            return 0; // Não dominou a Am. Sul
        }
    }

    // 2. Verifica Ásia (Índices AMERICA_SUL_COUNT até TOTAL_TERRITORIOS - 1)
    for (int i = AMERICA_SUL_COUNT; i < TOTAL_TERRITORIOS; i++) {
        if (strcmp(mapa[i].cor, corJogador) != 0) {
            return 0; // Não dominou a Ásia
        }
    }

    // Se passou pelos dois loops, o jogador venceu.
    return 1;
}

/**
 * @brief Aloca dinamicamente e configura a missão principal.
 * @return Um ponteiro para o struct Missao alocado.
 */
Missao* criarMissaoPrincipal() {
    printf("Criando missao estrategica (Alocacao Dinamica)...\n");

    // Aloca a estrutura da Missão (REQUISITO NÍVEL 3)
    Missao *missao = (Missao*)malloc(sizeof(Missao));
    if (missao == NULL) {
        printf("Erro critico: Falha ao alocar memoria para a missao!\n");
        return NULL;
    }

    // Aloca memória para a string de descrição (REQUISITO NÍVEL 3)
    const char *desc = "Objetivo: Conquistar a Asia e a America do Sul.";
    missao->descricao = (char*)malloc(strlen(desc) + 1); // +1 para o '\0'
    if (missao->descricao == NULL) {
        printf("Erro critico: Falha ao alocar memoria para a descricao da missao!\n");
        free(missao); // Libera o struct da missão antes de falhar
        return NULL;
    }

    // Configura a missão
    strcpy(missao->descricao, desc);
    missao->condicaoVitoria = &verificarVitoria_Asia_AmS; // Atribui o ponteiro da função

    printf("Missao criada: %s\n\n", missao->descricao);
    return missao;
}

/**
 * @brief Libera a memória alocada para a missão.
 * @param missao Ponteiro para a missão a ser liberada.
 */
void liberarMissao(Missao *missao) {
    if (missao != NULL) {
        free(missao->descricao); // Libera a string
        free(missao);           // Libera o struct
        printf("Memoria da missao liberada.\n");
    }
}


// --- FUNÇÃO PRINCIPAL (MAIN) ---

int main() {
    srand(time(NULL)); // Inicializa o gerador de números aleatórios

    const char *JOGADOR_ATUAL = "Azul"; // Define o jogador humano

    // Nível 1: Criação do vetor de structs
    Territorio mapa[TOTAL_TERRITORIOS];
    inicializarMapa(mapa, TOTAL_TERRITORIOS);

    // Nível 3: Criação da Missão com alocação dinâmica
    Missao *missaoPrincipal = criarMissaoPrincipal();
    if (missaoPrincipal == NULL) {
        return 1; // Encerra se a alocação da missão falhar
    }

    // Loop principal do jogo
    int rodada = 1;
    while (1) {
        printf("=== RODADA %d | Jogador: %s ===\n", rodada++, JOGADOR_ATUAL);
        exibirMapa(mapa, TOTAL_TERRITORIOS);

        // Nível 3: Verificação da condição de vitória
        if (missaoPrincipal->condicaoVitoria(mapa, TOTAL_TERRITORIOS, JOGADOR_ATUAL)) {
            printf("**********************************************\n");
            printf(" VITORIA! O jogador %s completou a missao!\n", JOGADOR_ATUAL);
            printf(" Missao: %s\n", missaoPrincipal->descricao);
            printf("**********************************************\n");
            break; // Termina o jogo
        }

        // Simulação de Turno (Nível 2: Ataque)
        int idxAtacante, idxDefensor;
        printf("Turno de Ataque (Jogador: %s). (Digite -1 para sair)\n", JOGADOR_ATUAL);
        printf("Digite o indice do territorio ATACANTE (deve ser seu): ");
        scanf("%d", &idxAtacante);

        if (idxAtacante == -1) break;

        printf("Digite o indice do territorio DEFENSOR (deve ser inimigo): ");
        scanf("%d", &idxDefensor);

        if (idxDefensor == -1) break;

        // Validação básica dos índices
        if (idxAtacante < 0 || idxAtacante >= TOTAL_TERRITORIOS ||
            idxDefensor < 0 || idxDefensor >= TOTAL_TERRITORIOS) {
            printf("Indices invalidos. Tente novamente.\n\n");
            continue;
        }

        // Validação de posse
        if (strcmp(mapa[idxAtacante].cor, JOGADOR_ATUAL) != 0) {
            printf("Ataque invalido: %s nao pertence ao jogador %s.\n\n", mapa[idxAtacante].nome, JOGADOR_ATUAL);
            continue;
        }
        
        // Chama a função de ataque passando os endereços (ponteiros)
        atacar(&mapa[idxAtacante], &mapa[idxDefensor]);

        // Simples IA "Vermelha" (ataca aleatoriamente um território "Azul" se possível)
        // (Isso é um bônus para o jogo andar)
        printf("--- Turno do Jogador 'Vermelho' ---\n");
        int iaAtacante = -1, iaDefensor = -1;
        // Encontra um território vermelho para atacar
        for(int i = AMERICA_SUL_COUNT; i < TOTAL_TERRITORIOS; i++) {
            if(mapa[i].tropas > 1) { iaAtacante = i; break; }
        }
        // Encontra um território azul para ser atacado
        for(int i = 0; i < AMERICA_SUL_COUNT; i++) {
            if(strcmp(mapa[i].cor, "Azul") == 0) { iaDefensor = i; break; }
        }
        
        if(iaAtacante != -1 && iaDefensor != -1) {
            atacar(&mapa[iaAtacante], &mapa[iaDefensor]);
        } else {
            printf("Jogador 'Vermelho' nao pode atacar.\n\n");
        }
    }

    // Nível 3: Liberação da memória alocada para a missão
    liberarMissao(missaoPrincipal);

    printf("\nFim do jogo. Obrigado por jogar!\n");
    return 0;
}