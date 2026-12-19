#include "jogo.h"
#include "terminal.h"

#include <chrono>
#include <cctype>
#include <iostream>
#include <string>
#include <thread>

namespace {

constexpr char TECLA_CIMA = '\x01';
constexpr char TECLA_BAIXO = '\x02';
constexpr char TECLA_ESQUERDA = '\x03';
constexpr char TECLA_DIREITA = '\x04';

char lerComando() {
    static int estadoEscape = 0;
    const char tecla = lerTecla();
    if (tecla == 0) return 0;

    if (estadoEscape == 0) {
        if (tecla == '\033') {
            estadoEscape = 1;
            return 0;
        }
        return tecla;
    }

    if (estadoEscape == 1) {
        if (tecla == '[' || tecla == 'O') {
            estadoEscape = 2;
            return 0;
        }
        estadoEscape = 0;
        return tecla;
    }

    estadoEscape = 0;
    switch (tecla) {
        case 'A': return TECLA_CIMA;
        case 'B': return TECLA_BAIXO;
        case 'C': return TECLA_DIREITA;
        case 'D': return TECLA_ESQUERDA;
        default: return 0;
    }
}

void desenhar(const Jogo& jogo) {
    std::string tabuleiro(static_cast<std::size_t>(LARGURA * ALTURA), ' ');
    for (std::size_t i = 1; i < jogo.cobra.size(); ++i) {
        const Pos& parte = jogo.cobra[i];
        tabuleiro[static_cast<std::size_t>(parte.y * LARGURA + parte.x)] = 'o';
    }

    if (!jogo.cobra.empty()) {
        const Pos& cabeca = jogo.cobra.front();
        tabuleiro[static_cast<std::size_t>(cabeca.y * LARGURA + cabeca.x)] = '@';
    }
    if (jogo.comida.x >= 0 && jogo.comida.x < LARGURA &&
        jogo.comida.y >= 0 && jogo.comida.y < ALTURA) {
        tabuleiro[static_cast<std::size_t>(jogo.comida.y * LARGURA + jogo.comida.x)] = '*';
    }

    std::cout << "\033[H+" << std::string(LARGURA, '-') << "+\n";
    for (int y = 0; y < ALTURA; ++y) {
        std::cout << '|';
        for (int x = 0; x < LARGURA; ++x) {
            std::cout << tabuleiro[static_cast<std::size_t>(y * LARGURA + x)];
        }
        std::cout << "|\n";
    }
    std::cout << '+' << std::string(LARGURA, '-') << "+\n"
              << "Pontos: " << jogo.pontos << "\n"
              << "Mover: WASD ou setas | Sair: Q\n"
              << std::flush;
}

void processarTecla(char tecla, Jogo& jogo, bool& sair) {
    if (tecla == 0) return;

    switch (tecla) {
        case TECLA_CIMA:    mudarDirecao(jogo, Direcao::cima); return;
        case TECLA_BAIXO:   mudarDirecao(jogo, Direcao::baixo); return;
        case TECLA_ESQUERDA: mudarDirecao(jogo, Direcao::esquerda); return;
        case TECLA_DIREITA: mudarDirecao(jogo, Direcao::direita); return;
        default: break;
    }

    switch (std::tolower(static_cast<unsigned char>(tecla))) {
        case 'w': mudarDirecao(jogo, Direcao::cima); break;
        case 's': mudarDirecao(jogo, Direcao::baixo); break;
        case 'a': mudarDirecao(jogo, Direcao::esquerda); break;
        case 'd': mudarDirecao(jogo, Direcao::direita); break;
        case 'q': sair = true; break;
        default: break;
    }
}

} // namespace

int main() {
    if (!terminalRaw()) {
        std::cerr << "Erro: execute o jogo em um terminal interativo.\n";
        return 1;
    }

    bool sair = false;
    bool jogarNovamente = true;
    while (jogarNovamente && !sair) {
        Jogo jogo = novoJogo();
        limparTela();
        desenhar(jogo);

        auto proximoPasso = std::chrono::steady_clock::now() +
                            std::chrono::milliseconds(esperaMs(jogo));
        while (!jogo.fimDeJogo && !sair) {
            processarTecla(lerComando(), jogo, sair);
            if (sair) break;

            const auto agora = std::chrono::steady_clock::now();
            if (agora >= proximoPasso) {
                atualizar(jogo);
                desenhar(jogo);
                proximoPasso = std::chrono::steady_clock::now() +
                               std::chrono::milliseconds(esperaMs(jogo));
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }

        if (sair) break;

        if (jogo.venceu) {
            std::cout << "Voce venceu! Pontuacao final: " << jogo.pontos << "\n";
        } else {
            std::cout << "Fim de jogo. Pontuacao final: " << jogo.pontos << "\n";
        }
        std::cout << "Pressione R para jogar novamente ou Q para sair.\n"
                  << std::flush;

        jogarNovamente = false;
        while (true) {
            const char tecla = lerComando();
            if (tecla != 0) {
                const char normalizada = static_cast<char>(
                    std::tolower(static_cast<unsigned char>(tecla)));
                if (normalizada == 'r') {
                    jogarNovamente = true;
                    break;
                }
                if (normalizada == 'q') break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
    }

    std::cout << "\n";
    return 0;
}
