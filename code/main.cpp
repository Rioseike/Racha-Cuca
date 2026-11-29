#include <iostream>
#include "tabuleiro.h"
#include "solucionador.h"
using namespace std;

int main() {
    for (int n = 4; n <= 6; n++) {
        int erros = 0;
        for (int semente = 1; semente <= 100; semente++) {
            Tabuleiro t(n);
            t.embaralhar(300, semente);

            vector<char> solucao = resolverCamadas(t);

            Tabuleiro copia = t;
            for (int i = 0; i < solucao.size(); i++) {
                copia.mover(solucao[i]);
            }

            bool ok = true;
            for (int r = 0; r <= n - 4; r++) {
                for (int c = 0; c < n; c++) {
                    if (copia.getPeca(r, c) != r * n + c + 1) {
                        ok = false;
                    }
                }
            }
            if (!ok) {
                erros++;
            }
        }
        cout << "N = " << n << ": " << erros << " erros em 100" << endl;
    }
    return 0;
}