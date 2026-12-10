#include "fatias.h"

//divide os pixels em n fatias
vector<int> dividirEmFatias(int total, int n) {
    int base = total / n;
    int resto = total % n;

    vector<int> fatias(n, base);

    //o que sobrar vai 1 pixel para cada uma das primeiras
    for (int i = 0; i < resto; i++) {
        fatias[i]++;
    }
    return fatias;
}

//soma as fatias anteriores para saber onde essa começa
int inicioDaFatia(const vector<int>& fatias, int indice) {
    int inicio = 0;
    for (int i = 0; i < indice; i++) {
        inicio += fatias[i];
    }
    return inicio;
}
