#include "jogo.h"

#include <algorithm>
#include <random>
#include <vector>

// Helpers para verificar a cobra e sortear comida em uma casa livre.

static std::mt19937 gerador{std::random_device{}()};

// Devolve true se a posicao p esta ocupada por algum pedaco da cobra.
static bool naCobra(const std::vector<Tipo>& cobra, Tipo p) {
    for (const Tipo& parte : cobra) {
        if (parte.x == p.x && parte.y == p.y) return true;
    }
    return false;
}

// Devolve uma posicao aleatoria do tabuleiro que NAO esta sobre a cobra.
static Pos sortearComida(const std::vector<Pos>& cobra) {
    std::vector<Pos> livres;
    livres.reserve(LARGURA * ALTURA - static_cast<int>(cobra.size()));

    for (int y = 0; y < ALTURA; ++y) {
        for (int x = 0; x < LARGURA; ++x) {
            Pos posicao{x, y};
            if (!naCobra(cobra, posicao)) livres.push_back(posicao);
        }
    }

    if (livres.empty()) return {-1, -1};
    std::uniform_int_distribution<std::size_t> sorteia(0, livres.size() - 1);
    return livres[sorteia(gerador)];
}

Jogo novoJogo() {
    Jogo jogo{};
    jogo.cobra.push_back({LARGURA / 2, ALTURA / 2});
    jogo.direcao = Direcao::direita;
    jogo.pontos = 0;
    jogo.fimDeJogo = false;
    jogo.venceu = false;
    jogo.comida = sortearComida(jogo.cobra);
    return jogo;
}

void mudarDirecao(Jogo& jogo, Direcao nova) {
    if (jogo.fimDeJogo || jogo.cobra.size() <= 1) {
        jogo.direcao = nova;
        return;
    }

    const bool reversa =
        (jogo.direcao == Direcao::cima && nova == Direcao::baixo) ||
        (jogo.direcao == Direcao::baixo && nova == Direcao::cima) ||
        (jogo.direcao == Direcao::esquerda && nova == Direcao::direita) ||
        (jogo.direcao == Direcao::direita && nova == Direcao::esquerda);

    if (!reversa) jogo.direcao = nova;
}

void atualizar(Jogo& jogo) {
    if (jogo.fimDeJogo) return;
    if (jogo.cobra.empty()) {
        jogo.fimDeJogo = true;
        return;
    }

    Pos novaCabeca = jogo.cobra.front();
    switch (jogo.direcao) {
        case Direcao::cima:      --novaCabeca.y; break;
        case Direcao::baixo:     ++novaCabeca.y; break;
        case Direcao::esquerda:  --novaCabeca.x; break;
        case Direcao::direita:   ++novaCabeca.x; break;
    }

    if (novaCabeca.x < 0 || novaCabeca.x >= LARGURA ||
        novaCabeca.y < 0 || novaCabeca.y >= ALTURA) {
        jogo.fimDeJogo = true;
        return;
    }

    const bool comeu = novaCabeca.x == jogo.comida.x &&
                       novaCabeca.y == jogo.comida.y;
    const std::size_t partesVerificadas =
        jogo.cobra.size() - (comeu ? 0 : 1);
    for (std::size_t i = 0; i < partesVerificadas; ++i) {
        if (jogo.cobra[i].x == novaCabeca.x &&
            jogo.cobra[i].y == novaCabeca.y) {
            jogo.fimDeJogo = true;
            return;
        }
    }

    jogo.cobra.insert(jogo.cobra.begin(), novaCabeca);
    if (!comeu) {
        jogo.cobra.pop_back();
        return;
    }

    jogo.pontos += 10;
    if (jogo.cobra.size() == static_cast<std::size_t>(LARGURA * ALTURA)) {
        jogo.fimDeJogo = true;
        jogo.venceu = true;
        return;
    }
    jogo.comida = sortearComida(jogo.cobra);
}

int esperaMs(const Jogo& jogo) {
    const int reducao = (jogo.pontos / 10) * 3;
    return std::max(60, 150 - reducao);
}
