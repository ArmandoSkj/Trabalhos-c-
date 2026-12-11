#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    srand(time(0));

    const int largura = 50;
    const int altura = 20;
    const int tamRaquete = 4;
    const int pontosParaGanhar = 5;
    string nome;

    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);

    bool jogarNovamente = true;

    while (jogarNovamente) {
        system("cls");
        int opcao = 0;

        // Menu de escolha de dificuldade
        cout << "==============================\n";
        cout << "         PONG EM C++          \n";
        cout << "==============================\n\n";
        cout << "Escolhe a dificuldade:\n";
        cout << "  [1] Facil\n";
        cout << "  [2] Medio\n";
        cout << "  [3] Dificil\n\n";
        cout << "Prime 1, 2 ou 3 (ESC para sair)...\n";
        cout << "Qual o seu nome jogador: ";
        cin >> nome;

        while (opcao == 0) {
            if (GetAsyncKeyState('1') & 0x8000) opcao = 1;
            else if (GetAsyncKeyState('2') & 0x8000) opcao = 2;
            else if (GetAsyncKeyState('3') & 0x8000) opcao = 3;
            else if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) return 0;
            Sleep(50);
        }

        // Configurar parâmetros consoante a dificuldade
        int velocidadeIA = 2;   // Quanto menor, mais rápida é a IA
        int chanceErroIA = 35;  // Percentagem de vezes que a IA falha

        if (opcao == 1) {
            velocidadeIA = 3;
            chanceErroIA = 40;
        } else if (opcao == 2) {
            velocidadeIA = 2.9;
            chanceErroIA = 35;
        } else if (opcao == 3) {
            velocidadeIA = 1;
            chanceErroIA = 15;
        }

        // Pequena pausa para não ler a tecla do menu no jogo
        Sleep(250);
        system("cls");

        int bolaX = largura / 2;
        int bolaY = altura / 2;
        int dirX = -1;
        int dirY = 1;

        int jogadorY = altura / 2 - 2;
        int iaY = altura / 2 - 2;

        int pontosJogador = 0;
        int pontosIA = 0;
        int frame = 0;
        int erroIA = 0;

        // Loop da partida
        while (pontosJogador < pontosParaGanhar && pontosIA < pontosParaGanhar) {
            frame++;

            // 1. Movimento do jogador
            if (GetAsyncKeyState('W') & 0x8000 || GetAsyncKeyState(VK_UP) & 0x8000) {
                jogadorY -= 1;
                if (jogadorY < 1) jogadorY = 1;
            }
            if (GetAsyncKeyState('S') & 0x8000 || GetAsyncKeyState(VK_DOWN) & 0x8000) {
                jogadorY += 1;
                if (jogadorY + tamRaquete > altura - 1) jogadorY = altura - 1 - tamRaquete;
            }
            if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
                return 0;
            }

            // 2. IA ajustada pela dificuldade escolhida
            if (frame % velocidadeIA == 0) {
                int centroIA = iaY + tamRaquete / 2;
                int alvoY = altura / 2;

                if (dirX > 0 && bolaX > largura / 3) {
                    alvoY = bolaY + (dirY * 2) + erroIA;
                }

                if (centroIA < alvoY - 1 && iaY + tamRaquete < altura - 1) {
                    iaY++;
                } else if (centroIA > alvoY + 1 && iaY > 1) {
                    iaY--;
                }
            }

            // 3. Mover a bola
            if (frame % 2 == 0) {
                bolaX += dirX;
                bolaY += dirY;

                // Colisão com teto e chão
                if (bolaY <= 1 || bolaY >= altura - 2) {
                    dirY = -dirY;
                }

                // Colisão com a raquete do Jogador
                if (bolaX <= 3 && bolaX >= 2 && bolaY >= jogadorY && bolaY < jogadorY + tamRaquete) {
                    dirX = 1;
                    if (rand() % 100 < chanceErroIA) {
                        erroIA = (rand() % 2 == 0) ? 3 : -3;
                    } else {
                        erroIA = 0;
                    }
                }

                // Colisão com a raquete da IA
                if (bolaX >= largura - 4 && bolaX <= largura - 3 && bolaY >= iaY && bolaY < iaY + tamRaquete) {
                    dirX = -1;
                }

                // Pontuação
                if (bolaX <= 0) {
                    pontosIA++;
                    bolaX = largura / 2;
                    bolaY = altura / 2;
                    dirX = 1;
                    erroIA = 0;
                } else if (bolaX >= largura - 1) {
                    pontosJogador++;
                    bolaX = largura / 2;
                    bolaY = altura / 2;
                    dirX = -1;
                    erroIA = 0;
                }
            }

            // 4. Desenhar o jogo
            COORD pos = {0, 0};
            SetConsoleCursorPosition(consoleHandle, pos);

            cout << nome << ": "<< pontosJogador << "/" << pontosParaGanhar
                 << "   |   IA: " << pontosIA << "/" << pontosParaGanhar
                 << "   (W/S | ESC sair)\n";

            for (int y = 0; y < altura; y++) {
                for (int x = 0; x < largura; x++) {
                    if (y == 0 || y == altura - 1) {
                        cout << "#";
                    } else if (x == 0 || x == largura - 1) {
                        cout << "|";
                    } else if (x == 2 && y >= jogadorY && y < jogadorY + tamRaquete) {
                        cout << "]";
                    } else if (x == largura - 3 && y >= iaY && y < iaY + tamRaquete) {
                        cout << "[";
                    } else if (x == bolaX && y == bolaY) {
                        cout << "O";
                    } else if (x == largura / 2) {
                        cout << ".";
                    } else {
                        cout << " ";
                    }
                }
                cout << "\n";
            }

            Sleep(30);
        }

        // Ecrã de fim de jogo
        system("cls");
        cout << "==============================\n";
        if (pontosJogador >= pontosParaGanhar) {
            cout << "     PARABENS! GANHASTE!      \n";
        } else {
            cout << "      A IA VENCEU O JOGO!     \n";
        }
        cout << "==============================\n\n";
        cout << "Resultado final: " << nome << pontosJogador << " - " << pontosIA << " IA\n\n";
        cout << "Prime [R] para jogar novamente ou [ESC] para sair.\n";

        while (true) {
            if (GetAsyncKeyState('R') & 0x8000) {
                Sleep(250);
                break;
            }
            if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
                jogarNovamente = false;
                break;
            }
            Sleep(50);
        }
    }

    return 0;
}
