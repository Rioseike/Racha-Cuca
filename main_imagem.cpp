#include <iostream>
#include "tabuleiro.h"
#include "solucionador.h"
#include "imagem.h"
#include "tela.h"
using namespace std;

//tira espaços e aspas das pontas
static string aparar(const string& texto) {
    const string sobras = " \t\r\n\"";
    size_t inicio = texto.find_first_not_of(sobras);
    if (inicio == string::npos) {
        return "";
    }
    size_t fim = texto.find_last_not_of(sobras);
    return texto.substr(inicio, fim - inicio + 1);
}

int main() {
    int n;
    cout << "Digite N (2 a 6): ";
    cin >> n;

    if (cin.fail() || !nValido(n)) {
        cout << "N invalido!" << endl;
        return 1;
    }

    //ler a sement
    int semente;
    cout << "digite a semente (num int): ";
    cin >> semente;

    if (cin.fail()) {
        cout << "semente invalida!" << endl;
        return 1;
    }
    //descarta o resto da linha antes de ler o caminho
    cin.ignore(1000, '\n');

    //pede o caminho até a imagem carregar
    Imagem imagem;
    while (true) {
        cout << "Caminho da imagem: ";
        string linha;
        if (!getline(cin, linha)) {
            return 1;
        }
        string erro;
        if (imagem.carregar(aparar(linha), n, erro)) {
            break;
        }
        cout << erro << endl;
    }
//calcula os passo
    int passos = n * n;
    if (n == 6) {
        passos = n * n + 20;
    }

    Tabuleiro t(n);
    t.embaralhar(passos, semente);

    //se o sorteio voltou ao resolvido, tenta de novo com mais passos
    while (t.estaResolvido()) {
        passos++;
        t = Tabuleiro(n);
        t.embaralhar(passos, semente);
    }

    //confere se cada peca aparece uma vez ou tem espaco vazio
    if (!t.pecasValidas()) {
        cout << "Erro: tabuleiro com pecas repetidas ou faltando!" << endl;
        return 1;
    }

    cout << "Calculando a solucao..." << endl;
    vector<char> solucao = resolverQualquer(t);

    cout << "Solucao com " << solucao.size() << " movimentos:" << endl;
    for (size_t i = 0; i < solucao.size(); i++) {
        cout << solucao[i] << " ";
    }
    cout << endl;

    //confere em uam copia se todos os movimentos são validos e se a imagem é reconstruida
    Tabuleiro conferencia = t;
    for (size_t i = 0; i < solucao.size(); i++) {
        if (!conferencia.mover(solucao[i])) {
            cout << "Erro: movimento invalido no passo " << i + 1 << endl;
            return 1;
        }
    }
    if (!conferencia.estaResolvido()) {
        cout << "Erro: a solucao nao reconstroi a imagem!" << endl;
        return 1;
    }
    cout << "Solucao conferida: todos os movimentos sao validos." << endl;

    mostrarTela(t, solucao, imagem);

    return 0;
}
