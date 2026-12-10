#ifndef IMAGEM_H
#define IMAGEM_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
using namespace std;

class Imagem {
public:
    //carrega e corta em n x n; se falhar, devolve false e explica em err
    bool carregar(const string& caminho, int n, string& erro);

    const sf::Texture& getPeca(int valor) const;
    int getLarguraCasa() const;
    int getAlturaCasa() const;

private:
    vector<sf::Texture> pecas;
    int larguraCasa = 0;
    int alturaCasa = 0;
};

#endif
