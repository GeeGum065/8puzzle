# 🧩 8-Puzzle Simulator

Simulador interativo do clássico **8-Puzzle** (quebra-cabeça deslizante 3×3) desenvolvido em **C**, com suporte a modo de jogo manual e resolução automática por inteligência artificial.

> Projeto Integrador 2025


---

## 📋 Sobre o Projeto

O **8-Puzzle** é um quebra-cabeça com 8 peças numeradas (1–8) dispostas em uma grade 3×3, com uma célula vazia. O objetivo é deslizar as peças até atingir a configuração final:

```
 +---+---+---+
 | 1 | 2 | 3 |
 +---+---+---+
 | 4 | 5 | 6 |
 +---+---+---+
 | 7 | 8 |   |
 +---+---+---+
```

O projeto oferece dois modos: jogar manualmente ou deixar a IA resolver usando algoritmos de busca clássicos.

---

## ✨ Funcionalidades

- **Modo Usuário:** jogue manualmente, digitando o número da peça que deseja mover
- **Modo IA:** escolha entre dois algoritmos para resolver automaticamente o puzzle
- **Replay da solução:** visualize passo a passo o caminho encontrado pela IA
- **Geração aleatória:** novos tabuleiros são gerados garantindo que sempre tenham solução (verificação por paridade de inversões)
- **Compatível com Windows e Linux/macOS**

---

## 🤖 Algoritmos de Busca

### BFS — Busca em Largura *(Breadth-First Search)*
- Utiliza uma **fila (FIFO)**
- **Garante a solução ótima** (menor número de movimentos)
- Explora os estados nível por nível
- Maior consumo de memória em puzzles com muitos passos

### IDDFS — Busca em Profundidade Iterativa *(Iterative Deepening DFS)*
- Utiliza uma **pilha (LIFO)**
- Combina a completude do BFS com o baixo consumo de memória do DFS
- Aumenta o limite de profundidade iterativamente até encontrar a solução
- Limite máximo de profundidade: **50 níveis**

---

## 🗂️ Estrutura do Código

```
8puzzle.c
│
├── Estruturas de dados
│   ├── state          — representa um estado do tabuleiro
│   ├── statesVisitados — lista de estados já explorados
│   ├── Pilha (LIFO)   — usada pelo IDDFS
│   └── Fila (FIFO)    — usada pelo BFS
│
├── Lógica do tabuleiro
│   ├── embaralhar_tabuleiro() — gera configuração aleatória solucionável
│   ├── ehSolucionavel()       — verifica paridade de inversões
│   ├── verificaVitoria()      — checa se o estado atual é o objetivo
│   └── desenhar_tabuleiro()   — renderiza o tabuleiro no terminal
│
├── Algoritmos de busca
│   ├── bfs()          — Busca em Largura
│   ├── iddfs()        — Busca em Profundidade Iterativa
│   └── dfs_limitado() — DFS com limite de profundidade (auxiliar do IDDFS)
│
├── Modo de jogo
│   ├── modo_usuario() — loop interativo para o jogador
│   └── modo_ia()      — menu de seleção de algoritmo + execução
│
└── main()             — menu principal e inicialização
```

---

## 🚀 Como compilar e executar

### Pré-requisitos
- Compilador C (GCC recomendado)

### Compilação

```bash
gcc -o 8puzzle 8puzzle.c
```

### Execução

```bash
./8puzzle
```

> **Windows:**
> ```cmd
> gcc -o 8puzzle.exe 8puzzle.c
> 8puzzle.exe
> ```

---

## 🎮 Como jogar

1. Ao iniciar, um tabuleiro aleatório é gerado automaticamente
2. Escolha uma opção no menu principal:
   - **1 — Usuário joga:** digite o número da peça adjacente ao espaço vazio para movê-la
   - **2 — IA resolve:** escolha BFS ou IDDFS; ao final, veja o replay da solução
   - **3 — Novo tabuleiro:** gera um novo estado inicial aleatório
   - **0 — Sair**

---

## ⚙️ Detalhes Técnicos

| Parâmetro | Valor |
|-----------|-------|
| Tamanho do tabuleiro | 3×3 |
| Representação do vazio | `-1` |
| Máximo de estados armazenados | 500.000 |
| Limite de profundidade (IDDFS) | 50 |
| Detecção de estados visitados | Busca linear com early exit |
| Cópia de tabuleiro | `memcpy` otimizado |
