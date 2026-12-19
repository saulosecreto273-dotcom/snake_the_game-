# Jogo da cobrinha em C++

Jogo da cobrinha em C++ com módulos separados para os tipos, as regras do jogo
e a entrada pelo terminal. O jogo roda em um terminal Linux, macOS ou WSL.

## Requisitos

- Compilador C++17, como `g++`
- `make`
- Terminal compatível com os recursos POSIX usados pelo módulo `terminal.cpp`

## Compilar e executar

Abra um terminal na pasta do projeto e rode:

```sh
make
./snake
```

O `make` compila o jogo em C++17 e cria o executável `snake`. O arquivo
`test.cpp` é um exemplo independente e não entra no jogo.

## Controles

- `W`, `A`, `S`, `D` ou as setas: mover a cobra
- `Q`: sair durante a partida
- `R`: começar outra partida depois de perder ou vencer

Comer a comida vale 10 pontos. A cobra acelera conforme a pontuação aumenta.
Bater na parede ou no próprio corpo encerra a partida.

## Limpar os arquivos gerados

```sh
make clean
```
