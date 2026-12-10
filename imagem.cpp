#include "imagem.h"
#include "fatias.h"
#include <fstream>

bool Imagem::carregar(const string& caminho, int n, string& erro) {
    //ve se o arquivo existe
    ifstream arquivo(caminho.c_str(), ios::binary);
    if (!arquivo) {
        erro = "Arquivo nao encontrado ou sem permissao de leitura.";
        return false;
    }
    arquivo.close();

    sf::Image original;
    if (!original.loadFromFile(caminho)) {
        erro = "O arquivo nao e uma imagem suportada (use PNG, JPG ou BMP).";
        return false;
    }

    int largura = original.getSize().x;
    int altura = original.getSize().y;
    if (largura < n || altura < n) {
        erro = "Imagem pequena demais para esse N.";
        return false;
    }

    vector<int> larguras = dividirEmFatias(largura, n);
    vector<int> alturas = dividirEmFatias(altura, n);

    //corta uma peça para cada numero, menos o espaço vazio
    vector<sf::Texture> novas(n * n - 1);
    for (int valor = 1; valor <= n * n - 1; valor++) {
        int linha = (valor - 1) / n;
        int coluna = (valor - 1) % n;

        sf::IntRect recorte(inicioDaFatia(larguras, coluna), inicioDaFatia(alturas, linha),
                            larguras[coluna], alturas[linha]);

        if (!novas[valor - 1].loadFromImage(original, recorte)) {
            erro = "Nao foi possivel criar as pecas (imagem grande demais?).";
            return false;
        }
    }

    pecas = novas;
    larguraCasa = larguras[0];
    alturaCasa = alturas[0];
    return true;
}

//getters
const sf::Texture& Imagem::getPeca(int valor) const {
    return pecas[valor - 1];
}

int Imagem::getLarguraCasa() const {
    return larguraCasa;
}

int Imagem::getAlturaCasa() const {
    return alturaCasa;
}
