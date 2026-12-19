#include "jogo.h"

#include <random>

// ============================================================
//  PARTE PRONTA (caixa-preta): numeros aleatorios e comida
//  Voce so precisa USAR: naCobra() e sortearComida().
// ============================================================

static std::mt19937 gerador{std::random_device{}()};

// Devolve true se a posicao p esta ocupada por algum pedaco da cobra.
static bool naCobra(const std::vector<Tipo>& cobra, Tipo p) {
    for (const Tipo& parte : cobra) {
        if (parte.x == p.x && parte.y == p.y) return true;
    }
    return false;
}

// Devolve uma posicao aleatoria do tabuleiro que NAO esta sobre a cobra.
static Tipo sortearComida(const std::vector<Tipo>& cobra) {
    std::uniform_int_distribution<int> sorteiaX(0, largura - 1);
    std::uniform_int_distribution<int> sorteiaY(0, altura - 1);

    Tipo comida;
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
    jogo.cobra.push_back({ largura / 2, altura / 2 });
    jogo.direcao = direcao::direita;
    jogo.pontos = 0;
    jogo.fimDeJogo = false;
    jogo.comida = sortearComida(jogo.cobra);
    return jogo;
}

void mudarDirecao(Jogo& jogo, direcao nova) {
    const bool opostas =
        (jogo.direcao == direcao::cima && nova == direcao::baixo) ||
        (jogo.direcao == direcao::baixo && nova == direcao::cima) ||
        (jogo.direcao == direcao::esquerda && nova == direcao::direita) ||
        (jogo.direcao == direcao::direita && nova == direcao::esquerda);
    if (!opostas) jogo.direcao = nova;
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
