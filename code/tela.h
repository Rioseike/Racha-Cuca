#ifndef TELA_H
#define TELA_H

#include "tabuleiro.h"
#include "imagem.h"
#include <vector>
using namespace std;

//abre a janela com o tabuleiro embaralhado e percorre a solução passo a passo
void mostrarTela(const Tabuleiro& inicial, const vector<char>& solucao, const Imagem& imagem);

#endif
