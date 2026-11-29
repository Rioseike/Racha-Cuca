#ifndef TABULEIRO_H
#define TABULEIRO_H

#include <bits/stdc++.h>
#include <string>
using namespace std;

//verifica se o valor da escala é permitido
bool nValido(int n);

class Tabuleiro {
public:
    Tabuleiro(int n);

    int getN() const;
    int getPeca(int linha, int coluna) const;
    int getLinhaVazio() const;
    int getColunaVazio() const;

    bool estaResolvido() const;
    void imprimir() const;

    bool podeMover(char direcao) const;
    bool mover(char direcao);

    void embaralhar(int passos, int semente);

    bool pecasValidas() const;

    string paraTexto() const;


private:
    int n;
    vector<vector<int>> casas;
    int linhaVazio;
    int colunaVazio;

};

#endif 