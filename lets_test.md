# 📄 `tipos.h`: os tipos do jogo

**Ordem de construção:** 1º (comece por aqui)
**Arquivos:** só `src/tipos.h` (não tem `.cpp`)

## Para que serve
É o "dicionário" do projeto: define os tipos e constantes que todos os outros arquivos usam. Como só tem declarações, não precisa de `.cpp`.

## O que você vai criar
1. Uma `struct Pos` com `x` e `y`.
2. Um `enum class Direcao` com 4 valores.
3. Duas constantes: `LARGURA` e `ALTURA`.

## Passo a passo

### 1. Proteção contra inclusão dupla
A primeira linha de **todo** `.h` é:
```cpp
#pragma once
```
Sem ela, se dois arquivos incluírem `tipos.h` ao mesmo tempo, o compilador reclama de definição repetida.

### 2. A posição
Uma coordenada no tabuleiro:
```cpp
struct Pos {
    int x;   // coluna
    int y;   // linha
};
```
> `y` cresce **para baixo** no terminal. Linha 0 é a de cima.

### 3. A direção
```cpp
enum class Direcao { Cima, Baixo, Esquerda, Direita };
```
Por que `enum class` e não `enum`? Porque o uso fica `Direcao::Cima`, o que evita conflito de nomes e deixa o código legível.

### 4. As constantes
```cpp
constexpr int LARGURA = 30;
constexpr int ALTURA  = 15;
```
`constexpr` = valor conhecido na compilação. É melhor que `#define` porque tem tipo.

## Por que não tem `.cpp`?
Porque nada aqui "executa": são só tipos e constantes. O `.cpp` é para funções com corpo.

## Como testar
Crie um `teste.cpp` temporário:
```cpp
#include <iostream>
#include "src/tipos.h"

int main() {
    Pos p = {3, 4};
    Direcao d = Direcao::Cima;
    std::cout << p.x << "," << p.y << " " << LARGURA << "x" << ALTURA << "\n";
    (void)d;
}
```
```bash
g++ -std=c++17 -Wall -Wextra teste.cpp -o teste && ./teste
```
Esperado: `3,4 30x15`. Depois apague o `teste.cpp`.

## ✅ Checklist
- [ ] `#pragma once` na primeira linha
- [ ] `Pos`, `Direcao`, `LARGURA`, `ALTURA` definidos
- [ ] Compila sem avisos

## 🎯 Desafio
Mude `LARGURA` e `ALTURA` e veja que o resto do jogo se adapta sozinho (quando estiver pronto). Esse é o benefício de usar constantes.