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

void terminalRaw() {
    tcgetattr(STDIN_FILENO, &configOriginal);
    flagsOriginais = fcntl(STDIN_FILENO, F_GETFL);

    termios t = configOriginal;
    t.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &t);
    fcntl(STDIN_FILENO, F_SETFL, flagsOriginais | O_NONBLOCK);

    ativo = true;
    std::atexit(terminalRestaurar);
    std::signal(SIGINT, aoInterromper);
    std::cout << "\033[?25l" << std::flush;
}

char lerTecla() {
    char c;
    char ultima = 0;
    while (read(STDIN_FILENO, &c, 1) > 0) ultima = c;
    return ultima;
}

void limparTela() {
    std::cout << "\033[2J" << std::flush;
}