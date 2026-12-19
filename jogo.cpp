#include "jogo.h"

#include <random>

// ============================================================
//  PARTE PRONTA (caixa-preta): numeros aleatorios e comida
//  Voce so precisa USAR: naCobra() e sortearComida().
// ============================================================

static std::mt19937 gerador{std::random_device{}()};

// Devolve true se a posicao p esta ocupada por algum pedaco da cobra.
static bool naCobra(const std::vector<Pos>& cobra, Pos p) {
    for (const Pos& parte : cobra) {
        if (parte.x == p.x && parte.y == p.y) return true;
    }
    return false;
}

// Devolve uma posicao aleatoria do tabuleiro que NAO esta sobre a cobra.
static Pos sortearComida(const std::vector<Pos>& cobra) {
    std::uniform_int_distribution<int> sorteiaX(0, LARGURA - 1);
    std::uniform_int_distribution<int> sorteiaY(0, ALTURA - 1);

    Pos comida;
    do {
        comida = { sorteiaX(gerador), sorteiaY(gerador) };
    } while (naCobra(cobra, comida));
    return comida;
}

// ============================================================
//  PARTE SUA: complete as funcoes abaixo (veja README_jogo.md)
// ============================================================

Jogo novoJogo() {
    Jogo jogo;
    // TODO: cobra com 1 pedaco no centro ({ LARGURA / 2, ALTURA / 2 })
    // TODO: direcao inicial = Direcao::Direita
    // TODO: pontos = 0 e fimDeJogo = false
    // TODO: comida = sortearComida(jogo.cobra)   (depois de criar a cobra!)
    return jogo;
}

void mudarDirecao(Jogo& jogo, Direcao nova) {
    // TODO: se 'nova' for o oposto da direcao atual, ignore.
    //       senao, jogo.direcao = nova;
    (void)jogo; (void)nova;
}

void atualizar(Jogo& jogo) {
    // TODO 1: calcule a nova cabeca (copie jogo.cobra[0] e mude x ou y)
    // TODO 2: bateu na parede ou naCobra(...)? -> fimDeJogo = true; return;
    // TODO 3: insira a cabeca nova na frente (insert no begin)
    // TODO 4: comeu a comida?
    //           sim -> pontos += 10 e sorteie nova comida (nao remova a cauda)
    //           nao -> pop_back()
    (void)jogo;
}

int esperaMs(const Jogo& jogo) {
    // TODO: comece em 150 ms e diminua 3 ms a cada 10 pontos; minimo 60 ms
    (void)jogo;
    return 150;
}