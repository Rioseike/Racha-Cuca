#include "tabuleiro.h"
#include<bits/stdc++.h>
using namespace std;

Tabuleiro::Tabuleiro(int n) {
    this->n = n;
    //      copia linhas embaixo            esse vetor coloca numeros 0 em todas as colunas
     casas = vector<vector<int>>(n, vector<int>(n, 0));

    //essas repetições atribuem o valor de cada casa em i e j
    int contador = 1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            casas[i][j] = contador;
            contador++;
        }
    }

    // mostra qual é o bloco vazio, e guarda onde ele está
    casas[n - 1][n - 1] = 0;
    linhaVazio = n - 1;
    colunaVazio = n - 1;
}

//Esses são os getters que pegam as informações dos tabuleiros
int Tabuleiro::getN() const {
    return n;
}

int Tabuleiro::getPeca(int linha, int coluna) const {
    return casas[linha][coluna];
}

int Tabuleiro::getLinhaVazio() const {
    return linhaVazio;
}

int Tabuleiro::getColunaVazio() const {
    return colunaVazio;
}

//Implementar a função que verifica se os numeros das casas estão em ordem
bool Tabuleiro::estaResolvido() const {
    int esperado = 1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == n - 1 && j == n - 1) {
                return casas[i][j] == 0;
            }
            //se for diferente do numero esperado na casa, o jogo continua
            if (casas[i][j] != esperado) {
                return false;
            }
            esperado++;
        }
    }
    //quando for true, o tabuleiro está resolvido
    return true;
}

//Essa função imprime os valores da casa para a gente visualizar o tabuleiro
void Tabuleiro::imprimir() const {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (casas[i][j] == 0) {
                cout << setw(3) << "_";
            } else {
                cout << setw(3) << casas[i][j];
            }
        }
        cout << endl;
    }
}

// vai conferir se mover uma peça nao deixará ela de fora da matriz
bool Tabuleiro::podeMover(char direcao) const {
    if (direcao == 'C') {
        return linhaVazio > 0;
    }
    if (direcao == 'B') {
        return linhaVazio < n - 1;
    }
    if (direcao == 'E') {
        return colunaVazio > 0;
    }
    if (direcao == 'D') {
        return colunaVazio < n - 1;
    }
    return false;
}

//Essa função vai mover o espaço vazio
bool Tabuleiro::mover(char direcao) {
    // conferindo com a outra função se é possível mover
    if (!podeMover(direcao)) {
        return false;
    }

    int novaLinha = linhaVazio;
    int novaColuna = colunaVazio;

    // mexe a linha ou coluna respectivamnete com o movimento
    if (direcao == 'C') {
        novaLinha--;
    }
    if (direcao == 'B') {
        novaLinha++;
    }
    if (direcao == 'E') {
        novaColuna--;
    }
    if (direcao == 'D') {
        novaColuna++;
    }

    //Responsável por trocar os valores de posição
    casas[linhaVazio][colunaVazio] = casas[novaLinha][novaColuna];
    casas[novaLinha][novaColuna] = 0;

    linhaVazio = novaLinha;
    colunaVazio = novaColuna;

    return true;
}


void Tabuleiro::embaralhar(int passos, int semente) {
    //escolhe a seed dos numeros sortidos
    mt19937 gerador(semente);
    char ultima = ' ';

    // distribui os numeros, limitados ao resto da divisão
        for (int i = 0; i < passos; i++) {
        bool moveu = false;

        while (!moveu) {
            int sorteio = gerador() % 4;
            char direcao = 'C';

            if (sorteio == 1) {
                direcao = 'B';
            }
            if (sorteio == 2) {
                direcao = 'E';
            }
            if (sorteio == 3) {
                direcao = 'D';
            }

            //se tiver o movimento oposto ao anterior, ele não irá fazer, garantindo melhor embaralhamento
            //guardando só quando 'moveu' é true, 'ultima' sempre reflete o que realmente aconteceu no tabuleiro.
            char oposta = ' ';
            if (ultima == 'C') {
                oposta = 'B';
            }
            if (ultima == 'B') {
                oposta = 'C';
            }
            if (ultima == 'E') {
                oposta = 'D';
            }
            if (ultima == 'D') {
                oposta = 'E';
            }
            // aqui inverte a direção
            if (direcao != oposta) {
                moveu = mover(direcao);
            if (moveu) {
                ultima = direcao;
                }
            }
        }
    }
}

//converte o tabuleiro em um texto
string Tabuleiro::paraTexto() const {
    string texto = "";
    //aqui percorre a matriz e coloca em uma string separando os numero por virgula
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            texto = texto + to_string(casas[i][j]) + ",";
        }
    }
    return texto;
}

//verifica se o tabuleiro esta em escala entre 2 e 6
bool nValido(int n) {
    return n >= 2 && n <= 6;
}

//Verificar se todas as peças, exceto a retirada, aparecem exatamente uma vez e se há apenas um espaço vazio.
bool Tabuleiro::pecasValidas() const {
    vector<int> contagem(n * n, 0);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int peca = casas[i][j];
            //if para ver se a posiçao existe 
            if (peca < 0 || peca >= n * n) {
                return false;
            }
            //cada peça soma 1 na psoição correspondente 
            contagem[peca]++;
        }
    }

    //verifica se aparecem apenas uma vez, sem repetição 
    for (int k = 0; k < n * n; k++) {
        if (contagem[k] != 1) {
            return false;
        }
    }
    return true;
}