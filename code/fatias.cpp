#include "fatias.h"

vector<int> dividirEmFatias(int total, int n) {
    int base = total / n;
    int resto = total % n;

    vector<int> fatias(n, base);
    //exemplo: 10 pixels em 3 fatias vira 4, 3, 3
    for (int i = 0; i < resto; i++) {
        fatias[i]++;
    }
    return fatias;
}

int inicioDaFatia(const vector<int>& fatias, int indice) {
    int inicio = 0;
    for (int i = 0; i < indice; i++) {
        inicio += fatias[i];
    }
    return inicio;
}
