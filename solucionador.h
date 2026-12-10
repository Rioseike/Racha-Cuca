#ifndef SOLUCIONADOR_H
#define SOLUCIONADOR_H
#include "tabuleiro.h"
#include <bits/stdc++.h>
using namespace std;

struct No {
    //Como o texto identifica o tabuleiro, ele funciona como um "ponteiro" para o pai
    string pai;
    char movimento;
    //cada tabuleiro aponta para o pai, e subindo de pai em pai chegamos à raiz de uma arvore
};

//devolve os movimentos                   nn deixa mexer no tabuleiro
vector<char> resolver(const Tabuleiro& inicial);

//calcula a diferença de onde a peça esta para onde ela deveria estar
int manhattan(const Tabuleiro& t);

//localizador de peça
void acharPeca(const Tabuleiro& t, int peca, int& linha, int& coluna);

//vai dividir o tabuleiro em partes para otimizar a organização 
vector<char> caminhoDoVazio(const Tabuleiro& t, int destL, int destC, const vector<vector<bool>>& bloqueada);

//a função de cima apenas calcula o traçado, essa função vai executar
void executar(Tabuleiro& t, const vector<char>& movimentos, vector<char>& solucao);

//troca a posição do vazio com o lugar dedestino de uma peça
void empurrarPeca(Tabuleiro& t, int linhaPeca, int colunaPeca, char direcao, vector<vector<bool>>& bloqueada, vector<char>& solucao);

//vamos usar empurrarPeca varias vezes ate chegar onde queremos
void levarPeca(Tabuleiro& t, int peca, int alvoL, int alvoC, vector<vector<bool>>& bloqueada, vector<char>& solucao);

//alinharemos primeiro uma linha
void arrumarLinha(Tabuleiro& t, int r, vector<vector<bool>>& bloqueada, vector<char>& solucao);

//termina de resolver a organização
vector<char> resolverCamadas(const Tabuleiro& inicial);

void levarPecaVertical(Tabuleiro& t, int peca, int alvoL, int alvoC, vector<vector<bool>>& bloqueada, vector<char>& solucao);

void arrumarColuna(Tabuleiro& t, int c, vector<vector<bool>>& bloqueada, vector<char>& solucao);

//essa ultima função vai resolver o 3x3 que ficou no canto do tabuleiro
void resolverCanto(Tabuleiro& t, vector<char>& solucao);

vector<char> resolverQualquer(const Tabuleiro& inicial);

#endif