# snake_the_game-
is the snake game made in c++

# 🐍 Cobrinha em C++: projeto com vários arquivos

Aqui o foco é **organizar um programa em módulos**, além de fazer a cobrinha funcionar.

## Estrutura

| Arquivo | Responsabilidade |
|---|---|
| `tipos.h` | `Pos`, `Direcao`, `LARGURA`, `ALTURA` (só declarações, sem `.cpp`) |
| `jogo.h/.cpp` | `struct Jogo` e as regras: mover, colidir, comer, pontuar |
| `tela.h/.cpp` | Desenhar o tabuleiro em ASCII |
| `terminal.h/.cpp` | Ler tecla sem Enter (caixa-preta, estude depois) |
| `recorde.h/.cpp` | Ler e gravar o recorde com `fstream` |
| `main.cpp` | Junta tudo no loop do jogo |
| `Makefile` | Compila cada `.cpp` e liga tudo |

Regra de ouro: **cada módulo faz uma coisa**. O `jogo` não sabe desenhar, a `tela` não sabe as regras.

## Como os arquivos se conectam

**`.h` (cabeçalho):** diz *o que existe* (declarações).
```cpp
// jogo.h
void atualizar(Jogo& jogo);
```

**`.cpp`:** diz *como funciona* (definições).
```cpp
// jogo.cpp
#include "jogo.h"
void atualizar(Jogo& jogo) { /* ... */ }
```

**Quem usa, inclui o `.h`:**
```cpp
// main.cpp
#include "jogo.h"
```

- `#pragma once` no topo de todo `.h` evita incluir o mesmo arquivo duas vezes.
- `#include <vector>` (aspas angulares) é da biblioteca padrão. `#include "jogo.h"` (aspas) é seu.
- `static` numa função do `.cpp` a deixa **privada** daquele arquivo (ex.: `naCobra`, `sortearComida`).

## Compilação em duas fases

1. **Compilar:** cada `.cpp` vira um `.o` (código de máquina ainda com "buracos").
2. **Ligar (link):** junta todos os `.o` e resolve os buracos, gerando `snake`.

O `make` faz isso e só recompila o que mudou.

## Bibliotecas padrão usadas

| Biblioteca | Pra quê |
|---|---|
| `<vector>` | Cobra e tabuleiro |
| `<string>` | Montar o desenho antes de imprimir |
| `<random>` | Sortear a comida (`mt19937`, `uniform_int_distribution`) |
| `<chrono>` + `<thread>` | Controlar a velocidade (`sleep_for`) |
| `<fstream>` | Recorde em `recorde.txt` |
| `<iostream>` | Saída no terminal |

## Compilar e rodar
```bash
make
./snake
```

## Erros típicos

| Erro | Causa |
|---|---|
| `undefined reference to 'atualizar'` | Esqueceu de compilar/ligar o `.cpp`, ou declarou no `.h` e não definiu |
| `multiple definition of ...` | Definiu função no `.h` (só declare lá) |
| `'Jogo' does not name a type` | Faltou `#include "jogo.h"` |

## Desafios
- Mapa que atravessa as bordas
- Obstáculos fixos
- Menu inicial e "jogar de novo"
- Trocar `vector` por `deque` e comparar