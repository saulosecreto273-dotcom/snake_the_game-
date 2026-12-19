#include "terminal.h"

#include <csignal>
#include <cstdlib>
#include <fcntl.h>
#include <iostream>
#include <termios.h>
#include <unistd.h>

static termios configOriginal;
static int flagsOriginais = 0;
static bool ativo = false;

void terminalRestaurar() {
    if (!ativo) return;
    ativo = false;
    tcsetattr(STDIN_FILENO, TCSANOW, &configOriginal);
    fcntl(STDIN_FILENO, F_SETFL, flagsOriginais);
    const char mostrarCursor[] = "\033[?25h";
    write(STDOUT_FILENO, mostrarCursor, sizeof(mostrarCursor) - 1);
}

static void aoInterromper(int) {  
    terminalRestaurar();
    _exit(0);
}

bool terminalRaw() {
    if (ativo) return true;

    if (tcgetattr(STDIN_FILENO, &configOriginal) == -1) return false;
    flagsOriginais = fcntl(STDIN_FILENO, F_GETFL);
    if (flagsOriginais == -1) return false;

    termios t = configOriginal;
    t.c_lflag &= ~(ICANON | ECHO);
    t.c_cc[VMIN] = 0;
    t.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &t) == -1) return false;
    if (fcntl(STDIN_FILENO, F_SETFL, flagsOriginais | O_NONBLOCK) == -1) {
        tcsetattr(STDIN_FILENO, TCSANOW, &configOriginal);
        return false;
    }

    ativo = true;
    std::atexit(terminalRestaurar);
    std::signal(SIGINT, aoInterromper);
    std::cout << "\033[?25l" << std::flush;
    return true;
}

char lerTecla() {
    char c = 0;
    return read(STDIN_FILENO, &c, 1) == 1 ? c : 0;
}

void limparTela() {
    std::cout << "\033[2J\033[H" << std::flush;
}
