#ifndef FATIAS_H
#define FATIAS_H

#include <vector>
using namespace std;

//divide 'total' pixels em n fatias; o resto vai de 1 em 1 para as primeiras
vector<int> dividirEmFatias(int total, int n);

//pixel onde a fatia 'indice' começa
int inicioDaFatia(const vector<int>& fatias, int indice);

#endif
