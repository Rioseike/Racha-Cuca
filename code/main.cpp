#include <iostream>
#include "tabuleiro.h"
#include "solucionador.h"
using namespace std;

int main() {
    //le o N e valida
    int n;
    cout << "Digite N (2 a 6): ";
    cin >> n;

    if (cin.fail() || !nValido(n)) {
        cout << "N invalido!" << endl;
        return 1;
    }

    //ler a seed 
    int semente;
    cout << "Digite a semente (um numero inteiro): ";
    cin >> semente;

    if (cin.fail()) {
        cout << "Semente invalida!" << endl;
        return 1;
    }

    //calcular quantos passos embaralhar
    int passos = 0;
    if (n < 4)
    {
     passos = 4 * n * n;
    }
    if (4 <= n < 5)
    {
     passos =  n * n;
    }

    if (n==6)
    {
     passos =  n * n + 20;
    }

    

    //criar e embaralhar o tabuleiro
    Tabuleiro t(n);
    t.embaralhar(passos, semente);

    cout << endl << "Tabuleiro embaralhado:" << endl;
    t.imprimir();

    //conferir se o tabuleiro está válido
    if (!t.pecasValidas()) {
        cout << "Erro: tabuleiro com pecas repetidas ou faltando!" << endl;
        return 1;
    }

    //resolver
    cout << endl << "Calculando a solucao..." << endl;
    vector<char> solucao = resolverQualquer(t);

    cout << "Solucao com " << solucao.size() << " movimentos:" << endl;
    for (size_t i = 0; i < solucao.size(); i++) {
        cout << solucao[i] << " ";
    }
    cout << endl;

    //mostrar a solução passo a passo
    for (size_t i = 0; i < solucao.size(); i++) {
        t.mover(solucao[i]);
        cout << endl << "Passo " << i + 1 << " (" << solucao[i] << "):" << endl;
        t.imprimir();
    }

    //conferir o resultado
    cout << endl << "Resolvido? " << (t.estaResolvido() ? "sim" : "nao") << endl;

    return 0;
}