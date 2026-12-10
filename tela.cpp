#include "tela.h"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <string>
using namespace std;

//movimento que desfaz o outro, usado para voltar um passo
static char direcaoOposta(char direcao) {
    if (direcao == 'C') {
        return 'B';
    }
    if (direcao == 'B') {
        return 'C';
    }
    if (direcao == 'E') {
        return 'D';
    }
    return 'E';
}

void mostrarTela(const Tabuleiro& inicial, const vector<char>& solucao, const Imagem& imagem) {
    //copia para não mecer no tabuleiro original
    Tabuleiro atual = inicial;
    int n = atual.getN();
    int total = solucao.size();
    int passo = 0;
    bool animando = false;

    float larguraCasa = imagem.getLarguraCasa();
    float alturaCasa = imagem.getAlturaCasa();

    //ajusta o tamanho da imagem para caber na tela
    float maiorLado = max(larguraCasa, alturaCasa) * n;
    float escala = min(900.f / (larguraCasa * n), 700.f / (alturaCasa * n));
    if (escala > 1.f) {
        escala = max(1.f, min(escala, 400.f / maiorLado));
    }


    //espaço entre as peças
    float espaco = 2.f / escala;
    float largura = n * larguraCasa + (n + 1) * espaco;
    float altura = n * alturaCasa + (n + 1) * espaco;

    sf::RenderWindow janela(sf::VideoMode(static_cast<unsigned>(largura * escala),
      static_cast<unsigned>(altura * escala)),
     "Racha Cuca", sf::Style::Titlebar | sf::Style::Close);
    janela.setView(sf::View(sf::FloatRect(0.f, 0.f, largura, altura)));
    janela.setFramerateLimit(60);

    sf::Clock relogio;

    while (janela.isOpen()) {
        int avanco = 0;

//le o teclado e o botao de fechar
sf::Event evento;
   while (janela.pollEvent(evento)) {
   if (evento.type == sf::Event::Closed) {
       janela.close();
}
    if (evento.type == sf::Event::KeyPressed) {
    if (evento.key.code == sf::Keyboard::Escape) {
    janela.close();
}
     if (evento.key.code == sf::Keyboard::Right || evento.key.code == sf::Keyboard::Space) {
      animando = false;
     avanco = 1;
  }
    if (evento.key.code == sf::Keyboard::Left) {
     animando = false;
      avanco = -1;
 }
  if (evento.key.code == sf::Keyboard::A) {
    animando = !animando;
    relogio.restart();
    }}}

        //na animação um mov a cada 0.5s
        if (animando && relogio.getElapsedTime().asSeconds() >= 0.5f) {
            avanco = 1;
            relogio.restart();
        }

        //avança ou volta um passo
        if (avanco == 1 && passo < total && atual.mover(solucao[passo])) {
            passo++;
        }
        if (avanco == -1 && passo > 0 && atual.mover(direcaoOposta(solucao[passo - 1]))) {
            passo--;
        }
        if (passo == total) {
            animando = false;
        }

        //o título 
        string titulo = "Racha Cuca - passo " + to_string(passo) + "/" + to_string(total);
        if (atual.estaResolvido()) {
            titulo += " - resolvido!";
        } else {
            titulo += " - setas: passo | A: animar";
        }
        janela.setTitle(titulo);

        //desenha as peças
        janela.clear(sf::Color(40, 40, 40));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int valor = atual.getPeca(i, j);
              
                if (valor == 0) {
                    continue;
                }
                sf::Sprite peca(imagem.getPeca(valor));
                peca.setPosition(espaco + j * (larguraCasa + espaco),
                                 espaco + i * (alturaCasa + espaco));
                janela.draw(peca);
            }
        }
        janela.display();
    }
}
