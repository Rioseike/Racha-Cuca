#ifndef IMAGEM_H
#define IMAGEM_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
using namespace std;

class Imagem {
public:
    //carrega e corta em n x n; se falhar, devolve false e explica em 'erro'
    bool carregar(const string& caminho, int n, string& erro);

    //valor vai de 1 a n²-1, igual aos números do tabuleiro
    const sf::Texture& getPeca(int valor) const;
    //tamanho da maior peça, usado como tamanho de cada casa na tela
    int getLarguraCasa() const;
    int getAlturaCasa() const;

private:
    vector<sf::Texture> pecas;
    int larguraCasa = 0;
    int alturaCasa = 0;
};

#endif
