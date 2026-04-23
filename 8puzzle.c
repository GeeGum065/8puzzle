/*
 * ============================================
 *           8-PUZZLE SIMULATOR
 *       Projeto Integrador 2025
 * ============================================
 *
 * Integrantes:
 *   Alice de Aguiar Pasolini         - RA: 25012938
 *   Enzo de Oliveira Guerra da Silva - RA: 25007153
 *   Guilherme Luis Cintra dos Santos - RA: 25004996
 *   Lavinia Oliveira dos Santos      - RA: 25894981
 *
 * ============================================
 */

/* ==================== BIBLIOTECAS ==================== */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

/* ==================== DEFINICOES ==================== */

#define N 9
#define TAM 3
#define MAX_ESTADOS 500000

/* ==================== ESTRUTURAS ==================== */

/* Estado do puzzle: tabuleiro, posicao do vazio, profundidade e pai */
typedef struct state {
    int tabu[TAM][TAM];
    int linha_vazio;
    int col_vazio;
    int profundidade;
    int indicePai;
    int indiceAtual;  /* Indice deste estado no array de visitados */
} state;

/* Lista de estados visitados */
typedef struct {
    state** states;
    int qtd;
    int maximo;
} statesVisitados;

/* No da Pilha (IDDFS) */
typedef struct no {
    state* info;
    struct no* prox;
} No;

/* Pilha - LIFO para IDDFS */
typedef struct pilha {
    No* Topo;
} Pilha;

/* No da Fila (BFS) */
typedef struct nos {
    state* info;
    struct nos* prox;
} Nos;

/* Fila - FIFO para BFS */
typedef struct fila {
    Nos* ini;
    Nos* fim;
} Fila;

/* ==================== FUNCOES AUXILIARES ==================== */

void limpar_tela(void) {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

/* ==================== PILHA (IDDFS) ==================== */

int vaziaPilha(Pilha* p) {
    return (p->Topo == NULL);
}

Pilha* CriaPilha(void) {
    Pilha* p = (Pilha*)malloc(sizeof(Pilha));
    p->Topo = NULL;
    return p;
}

void push(Pilha* p, state* v) {
    No* aux = (No*)malloc(sizeof(No));
    aux->info = v;
    aux->prox = p->Topo;
    p->Topo = aux;
}

state* pop(Pilha* p) {
    state* v;
    No* temp;
    if (vaziaPilha(p)) return NULL;
    v = p->Topo->info;
    temp = p->Topo;
    p->Topo = p->Topo->prox;
    free(temp);
    return v;
}

void liberaPilha(Pilha* p) {
    No* q = p->Topo;
    No* t;
    while (q != NULL) {
        t = q->prox;
        free(q);
        q = t;
    }
    free(p);
}

/* ==================== FILA (BFS) ==================== */

int VaziaFila(Fila* f) {
    return (f->ini == NULL);
}

Fila* CriaFila(void) {
    Fila* f = (Fila*)malloc(sizeof(Fila));
    f->ini = f->fim = NULL;
    return f;
}

void InsereFila(Fila* f, state* v) {
    Nos* p = (Nos*)malloc(sizeof(Nos));
    p->info = v;
    p->prox = NULL;
    if (f->fim != NULL)
        f->fim->prox = p;
    f->fim = p;
    if (f->ini == NULL)
        f->ini = f->fim;
}

state* RetiraFila(Fila* f) {
    state* v;
    Nos* temp;
    if (VaziaFila(f)) return NULL;
    v = f->ini->info;
    temp = f->ini;
    f->ini = f->ini->prox;
    if (f->ini == NULL)
        f->fim = NULL;
    free(temp);
    return v;
}

void liberaFila(Fila* f) {
    Nos* q = f->ini;
    Nos* t;
    while (q != NULL) {
        t = q->prox;
        free(q);
        q = t;
    }
    free(f);
}

/* ==================== ESTADOS VISITADOS ==================== */

statesVisitados* criarVisitados(void) {
    statesVisitados* sv = (statesVisitados*)malloc(sizeof(statesVisitados));
    sv->states = (state**)malloc(sizeof(state*) * MAX_ESTADOS);
    sv->maximo = MAX_ESTADOS;
    sv->qtd = 0;
    return sv;
}

void addstates(statesVisitados* sv, state* State) {
    if (sv->qtd >= sv->maximo) return;
    State->indiceAtual = sv->qtd;  /* Armazena o proprio indice */
    sv->states[sv->qtd++] = State;
}

/* Verifica se estado ja foi visitado - busca linear otimizada */
int verificavisitado(statesVisitados* sv, state* State) {
    int idx, i, j;
    int primeiro = State->tabu[0][0];

    for (idx = 0; idx < sv->qtd; idx++) {
        state* atual = sv->states[idx];

        /* Early exit: compara primeiro elemento antes do resto */
        if (atual->tabu[0][0] != primeiro) continue;

        /* Compara os 9 elementos em sequencia sem loops aninhados */
        if (atual->tabu[0][0] == State->tabu[0][0] &&
            atual->tabu[0][1] == State->tabu[0][1] &&
            atual->tabu[0][2] == State->tabu[0][2] &&
            atual->tabu[1][0] == State->tabu[1][0] &&
            atual->tabu[1][1] == State->tabu[1][1] &&
            atual->tabu[1][2] == State->tabu[1][2] &&
            atual->tabu[2][0] == State->tabu[2][0] &&
            atual->tabu[2][1] == State->tabu[2][1] &&
            atual->tabu[2][2] == State->tabu[2][2]) {
            return 1;
        }
    }

    return 0;
}

void liberaVisitados(statesVisitados* sv) {
    int i;
    for (i = 0; i < sv->qtd; i++) {
        free(sv->states[i]);
    }
    free(sv->states);
    free(sv);
}

/* ==================== TABULEIRO ==================== */

void desenhar_tabuleiro(int tab[TAM][TAM]) {
    int i, j;
    printf("\n +---+---+---+\n");
    for (i = 0; i < TAM; i++) {
        printf(" |");
        for (j = 0; j < TAM; j++) {
            if (tab[i][j] == -1) {
                printf("   |");
            } else {
                printf(" %d |", tab[i][j]);
            }
        }
        printf("\n +---+---+---+\n");
    }
}

void acharVazio(int matrix[TAM][TAM], int* linha, int* col) {
    int i, j;
    for (i = 0; i < TAM; i++) {
        for (j = 0; j < TAM; j++) {
            if (matrix[i][j] == -1) {
                *linha = i;
                *col = j;
                return;
            }
        }
    }
}

/* Conta inversoes para verificar se puzzle tem solucao */
int contaInversoes(int tabuleiro[TAM][TAM]) {
    int array[8];
    int k = 0;
    int i, j, inversoes = 0;

    for (i = 0; i < TAM; i++) {
        for (j = 0; j < TAM; j++) {
            if (tabuleiro[i][j] != -1) {
                array[k++] = tabuleiro[i][j];
            }
        }
    }

    for (i = 0; i < 8; i++) {
        for (j = i + 1; j < 8; j++) {
            if (array[i] > array[j]) {
                inversoes++;
            }
        }
    }
    return inversoes;
}

/* Puzzle solucionavel se inversoes eh par */
int ehSolucionavel(int tabuleiro[TAM][TAM]) {
    return (contaInversoes(tabuleiro) % 2 == 0);
}

void randArray(int array[]) {
    int i, j, t;
    for (i = N - 1; i > 0; i--) {
        j = rand() % (i + 1);
        t = array[j];
        array[j] = array[i];
        array[i] = t;
    }
}

/* Gera tabuleiro aleatorio solucionavel */
void embaralhar_tabuleiro(int mp[TAM][TAM]) {
    int v[N] = {-1, 1, 2, 3, 4, 5, 6, 7, 8};
    int cont, i, j;

    do {
        randArray(v);
        cont = 0;
        for (i = 0; i < TAM; i++) {
            for (j = 0; j < TAM; j++) {
                mp[i][j] = v[cont++];
            }
        }
    } while (!ehSolucionavel(mp));
}

/* Verifica se chegou no estado objetivo */
int verificaVitoria(int m[TAM][TAM]) {
    int esperado[TAM][TAM] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, -1}
    };
    int i, j;

    for (i = 0; i < TAM; i++) {
        for (j = 0; j < TAM; j++) {
            if (m[i][j] != esperado[i][j]) return 0;
        }
    }
    return 1;
}

/* ==================== EXIBICAO DA SOLUCAO ==================== */

/* Reconstroi e exibe o caminho da solucao */
void mostrarCaminho(statesVisitados* visitados, int indiceFinal) {
    int caminho[1000];
    int tamCaminho = 0;
    int atual = indiceFinal;
    int i;
    char opcao;

    while (atual != -1) {
        caminho[tamCaminho++] = atual;
        atual = visitados->states[atual]->indicePai;
    }

    printf("\n========================================\n");
    printf("         SOLUCAO ENCONTRADA!\n");
    printf("========================================\n");
    printf("Numero de movimentos: %d\n", tamCaminho - 1);
    printf("\nDeseja ver o replay da solucao? (s/n): ");
    scanf(" %c", &opcao);
    getchar();

    if (opcao != 's' && opcao != 'S') {
        printf("\n========================================\n");
        printf("         PUZZLE RESOLVIDO!\n");
        printf("========================================\n");
        return;
    }

    for (i = tamCaminho - 1; i >= 0; i--) {
        limpar_tela();
        if (i == tamCaminho - 1) {
            printf("\n======= ESTADO INICIAL =======\n");
        } else {
            printf("\n======= Passo %d =======\n", tamCaminho - 1 - i);
        }
        desenhar_tabuleiro(visitados->states[caminho[i]]->tabu);

        if (i > 0) {
            printf("\nPressione ENTER para proximo passo (ou 'q' para sair): ");
            opcao = getchar();
            if (opcao == 'q' || opcao == 'Q') {
                printf("\nReplay interrompido.\n");
                break;
            }
        }
    }
    printf("\n========================================\n");
    printf("         PUZZLE RESOLVIDO!\n");
    printf("========================================\n");
}

/* ==================== BFS - BUSCA EM LARGURA ==================== */

/*
 * Usa FILA (FIFO) - garante solucao otima
 * Se tabuleiro sem solucao, gera novo automaticamente
 */
void bfs(state* estado) {
    Fila* f;
    statesVisitados* visitados;
    state* atual;
    state* proximo;
    int i;
    int nova_linha, nova_col;

    while (!ehSolucionavel(estado->tabu)) {
        printf("Tabuleiro sem solucao! Gerando novo...\n");
        embaralhar_tabuleiro(estado->tabu);
        acharVazio(estado->tabu, &estado->linha_vazio, &estado->col_vazio);
    }

    f = CriaFila();
    visitados = criarVisitados();

    estado->indicePai = -1;
    estado->profundidade = 0;

    /* Adiciona estado inicial na estrutura */
    InsereFila(f, estado);
    addstates(visitados, estado);

    printf("\nExecutando BFS...\n");

    /* Enquanto a estrutura nao estiver vazia */
    while (!VaziaFila(f)) {
        /* Remove proximo estado da estrutura */
        atual = RetiraFila(f);

        /* Avalia estado - SE estado final, mostra solucao e encerra */
        if (verificaVitoria(atual->tabu)) {
            printf("\nSolucao encontrada!\n");
            printf("Estados explorados: %d\n", visitados->qtd);
            mostrarCaminho(visitados, atual->indiceAtual);
            liberaFila(f);
            liberaVisitados(visitados);
            return;
        }

        /* Adiciona estados seguintes (vizinhos) na estrutura */
        for (i = 0; i < 4; i++) {
            nova_linha = atual->linha_vazio;
            nova_col = atual->col_vazio;

            switch(i) {
                case 0: nova_linha--; break;
                case 1: nova_linha++; break;
                case 2: nova_col--; break;
                case 3: nova_col++; break;
            }

            if (nova_linha < 0 || nova_linha >= TAM || nova_col < 0 || nova_col >= TAM) {
                continue;
            }

            proximo = (state*)malloc(sizeof(state));

            /* Copia tabuleiro otimizada - usa memcpy */
            memcpy(proximo->tabu, atual->tabu, sizeof(int) * TAM * TAM);

            proximo->tabu[atual->linha_vazio][atual->col_vazio] = proximo->tabu[nova_linha][nova_col];
            proximo->tabu[nova_linha][nova_col] = -1;
            proximo->linha_vazio = nova_linha;
            proximo->col_vazio = nova_col;
            proximo->profundidade = atual->profundidade + 1;
            proximo->indicePai = atual->indiceAtual;

            if (!verificavisitado(visitados, proximo)) {
                addstates(visitados, proximo);
                InsereFila(f, proximo);
            } else {
                free(proximo);
            }
        }

        if (visitados->qtd % 10000 == 0) {
            printf("BFS: %d estados...\n", visitados->qtd);
        }
    }

    liberaFila(f);
    liberaVisitados(visitados);
}

/* ==================== IDDFS - BUSCA EM PROFUNDIDADE LIMITADA ITERATIVA ==================== */

/*
 * DFS com limite de profundidade
 * Usa PILHA (LIFO) - simula recursao de forma iterativa
 */
int dfs_limitado(state* estado, int limite, statesVisitados* visitados, int* encontrou) {
    Pilha* p;
    state* atual;
    state* proximo;
    int i;
    int nova_linha, nova_col;

    p = CriaPilha();

    estado->indicePai = -1;
    estado->profundidade = 0;

    /* Adiciona estado inicial na estrutura */
    push(p, estado);
    addstates(visitados, estado);

    /* Enquanto a estrutura nao estiver vazia */
    while (!vaziaPilha(p)) {
        /* Remove proximo estado da estrutura */
        atual = pop(p);

        /* Avalia estado - SE estado final, mostra solucao e encerra */
        if (verificaVitoria(atual->tabu)) {
            printf("\nSolucao encontrada!\n");
            printf("Estados explorados: %d\n", visitados->qtd);
            mostrarCaminho(visitados, atual->indiceAtual);
            liberaPilha(p);
            *encontrou = 1;
            return 1;
        }

        /* Adiciona estados seguintes se nao atingiu limite */
        if (atual->profundidade < limite) {
            for (i = 3; i >= 0; i--) {
                nova_linha = atual->linha_vazio;
                nova_col = atual->col_vazio;

                switch(i) {
                    case 0: nova_linha--; break;
                    case 1: nova_linha++; break;
                    case 2: nova_col--; break;
                    case 3: nova_col++; break;
                }

                if (nova_linha < 0 || nova_linha >= TAM || nova_col < 0 || nova_col >= TAM) {
                    continue;
                }

                proximo = (state*)malloc(sizeof(state));

                /* Copia tabuleiro otimizada - usa memcpy */
                memcpy(proximo->tabu, atual->tabu, sizeof(int) * TAM * TAM);

                proximo->tabu[atual->linha_vazio][atual->col_vazio] = proximo->tabu[nova_linha][nova_col];
                proximo->tabu[nova_linha][nova_col] = -1;
                proximo->linha_vazio = nova_linha;
                proximo->col_vazio = nova_col;
                proximo->profundidade = atual->profundidade + 1;
                proximo->indicePai = atual->indiceAtual;

                if (!verificavisitado(visitados, proximo)) {
                    addstates(visitados, proximo);
                    push(p, proximo);
                } else {
                    free(proximo);
                }
            }
        }
    }

    liberaPilha(p);
    return 0;
}

/* Aumenta limite iterativamente ate encontrar solucao */
void iddfs(state* estado) {
    int limite;
    int encontrou = 0;
    statesVisitados* visitados;
    state* copia;
    int x, y;

    printf("\nExecutando IDDFS...\n");

    for (limite = 0; limite <= 50 && !encontrou; limite++) {
        printf("Profundidade: %d\n", limite);

        visitados = criarVisitados();

        copia = (state*)malloc(sizeof(state));
        for (x = 0; x < TAM; x++) {
            for (y = 0; y < TAM; y++) {
                copia->tabu[x][y] = estado->tabu[x][y];
            }
        }
        acharVazio(copia->tabu, &copia->linha_vazio, &copia->col_vazio);
        copia->profundidade = 0;
        copia->indicePai = -1;

        if (dfs_limitado(copia, limite, visitados, &encontrou)) {
            liberaVisitados(visitados);
            return;
        }

        liberaVisitados(visitados);
    }
}

/* ==================== MODO USUARIO ==================== */

void mostrarMoviveis(int moviveis[4]) {
    int i, primeiro = 1;
    printf("\nPecas que voce pode mover: ");
    for (i = 0; i < 4; i++) {
        if (moviveis[i] > 0) {
            if (!primeiro) printf(", ");
            printf("%d", moviveis[i]);
            primeiro = 0;
        }
    }
    printf("\n");
}

void achaMoviveis(state* estado, int moviveis[4], int posicoes[4][2]) {
    int linha = estado->linha_vazio;
    int coluna = estado->col_vazio;
    int i;

    for (i = 0; i < 4; i++) {
        posicoes[i][0] = -1;
        posicoes[i][1] = -1;
        moviveis[i] = -1;
    }

    if (linha - 1 >= 0) {
        posicoes[0][0] = linha - 1;
        posicoes[0][1] = coluna;
        moviveis[0] = estado->tabu[linha - 1][coluna];
    }

    if (linha + 1 < TAM) {
        posicoes[1][0] = linha + 1;
        posicoes[1][1] = coluna;
        moviveis[1] = estado->tabu[linha + 1][coluna];
    }

    if (coluna - 1 >= 0) {
        posicoes[2][0] = linha;
        posicoes[2][1] = coluna - 1;
        moviveis[2] = estado->tabu[linha][coluna - 1];
    }

    if (coluna + 1 < TAM) {
        posicoes[3][0] = linha;
        posicoes[3][1] = coluna + 1;
        moviveis[3] = estado->tabu[linha][coluna + 1];
    }
}

int numeroValido(int num, int moviveis[4]) {
    int i;
    for (i = 0; i < 4; i++) {
        if (moviveis[i] == num) return 1;
    }
    return 0;
}

void moverPeca(state* estado, int num, int moviveis[4], int posicoes[4][2]) {
    int i;
    for (i = 0; i < 4; i++) {
        if (moviveis[i] == num) {
            estado->tabu[estado->linha_vazio][estado->col_vazio] = num;
            estado->tabu[posicoes[i][0]][posicoes[i][1]] = -1;
            estado->linha_vazio = posicoes[i][0];
            estado->col_vazio = posicoes[i][1];
            return;
        }
    }
}

void modo_usuario(state* estado) {
    int movimentos_feitos = 0;
    int escolha;
    int moviveis[4];
    int posicoes[4][2];

    while (1) {
        limpar_tela();
        printf("\n======= 8-PUZZLE - MODO USUARIO =======\n");
        printf("Movimentos: %d\n", movimentos_feitos);
        desenhar_tabuleiro(estado->tabu);

        if (verificaVitoria(estado->tabu)) {
            printf("\n*** PARABENS! Voce venceu em %d movimentos! ***\n", movimentos_feitos);
            printf("Pressione ENTER para voltar ao menu...");
            getchar();
            getchar();
            return;
        }

        achaMoviveis(estado, moviveis, posicoes);
        mostrarMoviveis(moviveis);

        printf("\nDigite o numero da peca para mover (0 para sair): ");
        if (scanf("%d", &escolha) != 1) {
            printf("Entrada invalida!\n");
            while (getchar() != '\n');
            continue;
        }

        if (escolha == 0) {
            return;
        }

        if (numeroValido(escolha, moviveis)) {
            moverPeca(estado, escolha, moviveis, posicoes);
            movimentos_feitos++;
        } else {
            printf("\nO numero %d nao pode ser movido!\n", escolha);
            printf("Pressione ENTER...");
            getchar();
            getchar();
        }
    }
}

/* ==================== MODO IA ==================== */

void modo_ia(state* estado) {
    int opcao;
    state* copia;
    int x, y;

    limpar_tela();
    printf("\n======= 8-PUZZLE - MODO IA =======\n");
    desenhar_tabuleiro(estado->tabu);

    printf("\nEscolha o algoritmo:\n");
    printf("1 - BFS (Busca em Largura)\n");
    printf("2 - IDDFS (Busca em Profundidade Limitada Iterativa)\n");
    printf("0 - Voltar\n");
    printf("Opcao: ");
    scanf("%d", &opcao);
    getchar();

    if (opcao == 0) return;

    copia = (state*)malloc(sizeof(state));
    for (x = 0; x < TAM; x++) {
        for (y = 0; y < TAM; y++) {
            copia->tabu[x][y] = estado->tabu[x][y];
        }
    }
    acharVazio(copia->tabu, &copia->linha_vazio, &copia->col_vazio);

    switch(opcao) {
        case 1:
            bfs(copia);
            break;
        case 2:
            iddfs(copia);
            break;
        default:
            printf("Opcao invalida!\n");
            free(copia);
    }

    printf("\nPressione ENTER para voltar ao menu...");
    getchar();
}

/* ==================== MAIN ==================== */

int main(void) {
    state estado;
    int opcao;

    srand((unsigned int)time(NULL));

    embaralhar_tabuleiro(estado.tabu);
    acharVazio(estado.tabu, &estado.linha_vazio, &estado.col_vazio);

    while (1) {
        limpar_tela();
        printf("\n");
        printf("+========================================+\n");
        printf("|         8-PUZZLE SIMULATOR            |\n");
        printf("|       Projeto Integrador 2025         |\n");
        printf("+========================================+\n");
        printf("\n Tabuleiro atual:");
        desenhar_tabuleiro(estado.tabu);

        printf("\n MENU PRINCIPAL:\n");
        printf(" 1 - Usuario joga\n");
        printf(" 2 - IA resolve\n");
        printf(" 3 - Novo tabuleiro\n");
        printf(" 0 - Sair\n");
        printf("\n Opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch(opcao) {
            case 1:
                modo_usuario(&estado);
                break;
            case 2:
                modo_ia(&estado);
                break;
            case 3:
                embaralhar_tabuleiro(estado.tabu);
                acharVazio(estado.tabu, &estado.linha_vazio, &estado.col_vazio);
                printf("\nNovo tabuleiro gerado!\n");
                break;
            case 0:
                printf("\nObrigado por jogar!\n");
                return 0;
            default:
                printf("\nOpcao invalida!\n");
        }
    }

    return 0;
}
