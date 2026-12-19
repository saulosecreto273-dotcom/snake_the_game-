# 📄 `jogo.h` / `jogo.cpp`: as regras do jogo

**Ordem de construção:** 3º (o módulo mais importante)
**Arquivos:** `src/jogo.h` e `src/jogo.cpp`
**Depende de:** `tipos.h`

## Para que serve
Guarda o **estado** do jogo e as **regras**. Este módulo **não desenha nada e não lê tecla**: só calcula. É isso que o deixa fácil de testar e de entender.

## O que você vai criar

| Item | Função |
|---|---|
| `struct Jogo` | Guarda cobra, comida, direção, pontos e se acabou |
| `novoJogo()` | Cria o jogo inicial |
| `mudarDirecao()` | Troca a direção (sem virar 180°) |
| `atualizar()` | Avança um passo |
| `esperaMs()` | Quanto esperar entre passos (velocidade) |
| `naCobra()` *(privada)* | Essa posição está ocupada pela cobra? |
| `sortearComida()` *(privada)* | Escolhe um lugar livre pra comida |

## Passo 1: `jogo.h`
```cpp
#pragma once

#include <vector>
#include "tipos.h"

struct Jogo {
    std::vector<Pos> cobra;   // cobra[0] e a cabeca
    Pos comida;
    Direcao direcao;
    int pontos;
    bool fimDeJogo;
};

Jogo novoJogo();
void mudarDirecao(Jogo& jogo, Direcao nova);
void atualizar(Jogo& jogo);
int  esperaMs(const Jogo& jogo);
```
Repare: `naCobra` e `sortearComida` **não** aparecem aqui. São detalhes internos.

## Passo 2: `jogo.cpp`, funções privadas
Comece com os includes e o gerador de números aleatórios:
```cpp
#include "jogo.h"
#include <random>

static std::mt19937 gerador{std::random_device{}()};
```

**`naCobra(cobra, p)`**: percorra o `vector` e devolva `true` se algum pedaço tiver o mesmo `x` e `y` de `p`.

**`sortearComida(cobra)`**: sorteie `x` entre `0` e `LARGURA-1` e `y` entre `0` e `ALTURA-1` com `std::uniform_int_distribution<int>`. Repita (`do { } while`) enquanto a posição estiver sobre a cobra.

Marque essas duas como `static`.

## Passo 3: `novoJogo()`
- Cobra com **um** pedaço no centro: `{ LARGURA / 2, ALTURA / 2 }`
- Direção: `Direcao::Direita`
- `pontos = 0`, `fimDeJogo = false`
- Comida: `sortearComida(...)` (depois de criar a cobra!)

## Passo 4: `mudarDirecao()`
Se a nova direção é **o oposto** da atual (Cima↔Baixo, Esquerda↔Direita), **ignore**. Senão, atribua. Sem isso, a cobra vira 180° e "se come" instantaneamente.

## Passo 5: `atualizar()`: o coração
Siga esta receita, sempre nesta ordem:

1. **Calcule a nova cabeça:** copie `cobra[0]` e mude `x` ou `y` em 1 conforme a direção (`switch`).
2. **Colisão:** se saiu do tabuleiro (`x < 0`, `x >= LARGURA`, `y < 0`, `y >= ALTURA`) **ou** `naCobra(...)`: `fimDeJogo = true; return;`
3. **Entre a cabeça nova na cobra:** `cobra.insert(cobra.begin(), cabeca);`
4. **Comeu?** (cabeça na mesma posição da comida)
   - Sim: some 10 pontos e sorteie nova comida. **Não** remova a cauda: a cobra cresceu.
   - Não: `cobra.pop_back();`: a cobra só andou.

> 🧠 **A ideia central do jogo:** andar = entra cabeça + sai cauda. Crescer = entra cabeça e a cauda fica.

**Caso especial:** se a cobra ocupar o tabuleiro inteiro (`cobra.size() == LARGURA * ALTURA`), o `sortearComida` entraria em loop infinito. Trate: marque `fimDeJogo = true` (você ganhou!) em vez de sortear.

## Passo 6: `esperaMs()`
Começa em 150 ms e diminui 3 ms a cada comida (`pontos / 10`), com mínimo de 60 ms.

## Como testar (sem tela nenhuma)
```cpp
// teste.cpp
#include <iostream>
#include "src/jogo.h"

int main() {
    Jogo j = novoJogo();
    for (int i = 0; i < 5; i++) {
        atualizar(j);
        std::cout << "cabeca: " << j.cobra[0].x << "," << j.cobra[0].y << "\n";
    }
    mudarDirecao(j, Direcao::Cima);
    atualizar(j);
    std::cout << "cabeca: " << j.cobra[0].x << "," << j.cobra[0].y << "\n";
    // forcar colisao com a parede:
    for (int i = 0; i < 100 && !j.fimDeJogo; i++) atualizar(j);
    std::cout << "fim? " << j.fimDeJogo << "\n";
}
```
```bash
g++ -std=c++17 -Wall -Wextra teste.cpp src/jogo.cpp -o teste && ./teste
```
Esperado: o `x` aumenta de 1 em 1, depois o `y` diminui, e no final `fim? 1`.

## ✅ Checklist
- [ ] A cobra anda para a direita sozinha
- [ ] `mudarDirecao(Cima)` faz subir; `mudarDirecao(Esquerda)` enquanto vai pra direita é ignorado
- [ ] Bater na parede ativa `fimDeJogo`
- [ ] Comer aumenta o tamanho da cobra e os pontos
- [ ] A comida nunca nasce em cima da cobra

## ⚠️ Erros comuns
| Sintoma | Causa |
|---|---|
| Cobra não cresce | Fez `pop_back()` mesmo depois de comer |
| Cobra cresce sempre | Esqueceu o `pop_back()` no caso de não comer |
| Crash ao iniciar | Sorteou a comida antes de criar a cobra |
| `undefined reference to atualizar` | Esqueceu de incluir `src/jogo.cpp` no comando |

## 🎯 Desafios
- Fazer a parede "dar a volta": `x = (x + LARGURA) % LARGURA`
- Adicionar um campo `pausado` em `Jogo`