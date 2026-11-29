#include <iostream>
#include "tabuleiro.h"
#include "solucionador.h"
using namespace std;

int main() {
    
    int n;
    cout << "Digite N (2 a 6): ";
    cin >> n;

    if (cin.fail() || !nValido(n)) {
        cout << "N invalido!" << endl;
        return 1;
    }

    Tabuleiro t(n);
    t.embaralhar(20, 7);

    cout << "Pecas validas? " << (t.pecasValidas() ? "sim" : "nao") << endl;

    t.imprimir();

    vector<char> solucao = resolver(t);

    cout << "Solucao (" << solucao.size() << " movimentos): ";
    for (int i = 0; i < solucao.size(); i++) {
        cout << solucao[i] << " ";
    }
    cout << endl;

    // aplica a solução para conferir
    for (int i = 0; i < solucao.size(); i++) {
        t.mover(solucao[i]);
    }
    cout << "Resolvido? " << (t.estaResolvido() ? "sim" : "nao") << endl;
    
    
    return 0;
}   