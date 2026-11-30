#include "imagem.h"
#include "fatias.h"
#include <fstream>

bool Imagem::carregar(const string& caminho, int n, string& erro) {
    //confere primeiro se o arquivo abre, para dar uma mensagem clara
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
    //cada peça precisa ter pelo menos 1 pixel
    if (largura < n || altura < n) {
        erro = "Imagem pequena demais para esse N.";
        return false;
    }

    vector<int> larguras = dividirEmFatias(largura, n);
    vector<int> alturas = dividirEmFatias(altura, n);

    vector<sf::Texture> novas(n * n - 1);
    //vai até n²-1, então a peça do canto inferior direito fica de fora
    for (int valor = 1; valor <= n * n - 1; valor++) {
        //posição original da peça na imagem
        int linha = (valor - 1) / n;
        int coluna = (valor - 1) % n;

        sf::IntRect recorte(inicioDaFatia(larguras, coluna), inicioDaFatia(alturas, linha),
                            larguras[coluna], alturas[linha]);

        //copia só o recorte, sem girar nem esticar
        if (!novas[valor - 1].loadFromImage(original, recorte)) {
            erro = "Nao foi possivel criar as pecas (imagem grande demais?).";
            return false;
        }
    }

    pecas = novas;
    //a primeira fatia é sempre a maior
    larguraCasa = larguras[0];
    alturaCasa = alturas[0];
    return true;
}

const sf::Texture& Imagem::getPeca(int valor) const {
    return pecas[valor - 1];
}

int Imagem::getLarguraCasa() const {
    return larguraCasa;
}

int Imagem::getAlturaCasa() const {
    return alturaCasa;
}
