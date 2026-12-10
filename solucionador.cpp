#include "solucionador.h"
#include <bits/stdc++.h>
using namespace std;

vector<char> resolver(const Tabuleiro& inicial) {
    //essa sera a lista dos movimentos, q começa vazia
    vector<char> caminho;

    // se ja estiver resolvida, a lista é vazia
    if (inicial.estaResolvido()){
        return caminho;
    }

    queue<Tabuleiro> fila;
    //tabela hash, com a chave sendo o texto do tabuleiro, e o no sendo o valor
    unordered_map<string, No> caderno;

    //o nó raiz é o primeiro, ent nao tem um pai
    No raiz;
    raiz.pai = "";
    raiz.movimento = ' ';
    //anota a casa principal
    caderno[inicial.paraTexto()] = raiz;
    //coloca a casa na fila.
    fila.push(inicial);

    //enquanto a fila nn esvaziar, vai repetindo
     while (!fila.empty()) {
        //destaca o primeiro da fila e coloca em atual
        Tabuleiro atual = fila.front();
        fila.pop();

        char direcoes[4] = {'C', 'B', 'E', 'D'};
        //  percorre as 4 direções 
            for (int k = 0; k < 4; k++) {
                char dir = direcoes[k];

                //se a direção é incorreta, pula e faz a proxima direção 
                if (!atual.podeMover(dir)) {
                    continue;
                }

                //copia o tabuleiro atual para mexermos apenas na cópia e mantendo o original
                Tabuleiro vizinho = atual;
                //faz a movimento na copia
                vizinho.mover(dir);

                string chave = vizinho.paraTexto();

                //se uma casa ja foi verificada, não volta nela 
                if (caderno.count(chave) > 0) {
                    continue;
                }

                //cria um no da casa
                No novo;
                //mostra de onde veio
                novo.pai = atual.paraTexto();
                //mostra de qual casa viemos 
                novo.movimento = dir;
                //anota onde passou
                caderno[chave] = novo;


                //coloca a casa na fila para ser verificada depois 
                fila.push(vizinho);

                if (vizinho.estaResolvido()) {
                    // achamos a saída, agora voltamos pelos pais
                    string atualChave = chave;
                    while (caderno[atualChave].pai != "") {
                        caminho.push_back(caderno[atualChave].movimento);
                        atualChave = caderno[atualChave].pai;
                    }
                    
                    //invertemos pois o caminho está de trás para frente
                    reverse(caminho.begin(), caminho.end());
                    return caminho;
                }
            }
        }
    return caminho;
}

//Vai calcular qual a distancia de uma peça ate sua posição correta
/* int manhattan(const Tabuleiro& t) {
    //pega o tamanho do tabuleiro
    int n = t.getN();
    int soma = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            //pega o numero que esta na casa (i,j)
            int peca = t.getPeca(i, j);

            //ignora se a peça for o espaço vazio
            if (peca == 0) {
                continue;
            }

            // calcula onde cada peça deveria estar
            int linhaCerta = (peca - 1) / n;
            int colunaCerta = (peca - 1) % n;

            //diferença de onde a peça esta na linha com onde ela deveria estar
            int difLinha = i - linhaCerta;
            //se for negativo, fica positivo
            if (difLinha < 0) {
                difLinha = -difLinha;
            }

            //diferença de onde a peça esta na coluna com onde ela deveria estar
            int difColuna = j - colunaCerta;
            //se for negativo, fica positivo
            if (difColuna < 0) {
                difColuna = -difColuna;
            }

            //soma a distancia da peça
            soma = soma + difLinha + difColuna;
        }
    }

    return soma;
}*/

//função simples para achar uma peça em (i,j)
void acharPeca(const Tabuleiro& t, int peca, int& linha, int& coluna) {
    int n = t.getN();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (t.getPeca(i, j) == peca) {
                linha = i;
                coluna = j;
                return;
            }
        }
    }
}

vector<char> caminhoDoVazio(const Tabuleiro& t, int destL, int destC, const vector<vector<bool>>& bloqueada) {
    
    int n = t.getN();
    vector<char> caminho;

    int iniL = t.getLinhaVazio();
    int iniC = t.getColunaVazio();

    if (iniL == destL && iniC == destC) {
        return caminho;
    }

    //lembrar por onde o vazio já passou
    vector<vector<bool>> visitada(n, vector<bool>(n, false));
    //letra do movimento que usamos para chegar na casa
    vector<vector<char>> veioPor(n, vector<char>(n, ' '));
    queue<pair<int, int>> fila;

    visitada[iniL][iniC] = true;
    fila.push(make_pair(iniL, iniC));

    
    char letras[4] = {'C', 'B', 'E', 'D'};
    int difL[4] = {-1, 1, 0, 0};
    int difC[4] = {0, 0, -1, 1};

    while (!fila.empty()) {
        pair<int, int> atual = fila.front();
        fila.pop();

        int l = atual.first;
        int c = atual.second;

        for (int k = 0; k < 4; k++) {
            int nl = l + difL[k];
            int nc = c + difC[k];

            if (nl < 0 || nl >= n || nc < 0 || nc >= n) {
                continue;
            }
            if (bloqueada[nl][nc] || visitada[nl][nc]) {
                continue;
            }

            visitada[nl][nc] = true;
            veioPor[nl][nc] = letras[k];
            fila.push(make_pair(nl, nc));

                //achamos o destino
                if (nl == destL && nc == destC) {
                
                //posições que vão de tras pra frente começando pelo destino
                int cl = destL;
                int cc = destC;

                //repete ate voltar da posiçao incial do vazio
                while (cl != iniL || cc != iniC) {
                    //letras que usamos para chegar ate a casa 
                    char letra = veioPor[cl][cc];
                    caminho.push_back(letra);

                    //os IFs trocam pelo sentido oposto do que veio 
                    if (letra == 'C') {
                        cl++;
                    }
                    if (letra == 'B') {
                        cl--;
                    }
                    if (letra == 'E') {
                        cc++;
                    }
                    if (letra == 'D') {
                        cc--;
                    }
                }

                //subimos do fim para o começo, então invertemos
                reverse(caminho.begin(), caminho.end());
                return caminho;
            }
        }
    }

    return caminho;
}

void executar(Tabuleiro& t, const vector<char>& movimentos, vector<char>& solucao) {
    for (int i = 0; i < movimentos.size(); i++) {
        t.mover(movimentos[i]);
        solucao.push_back(movimentos[i]);
    }
}

void empurrarPeca(Tabuleiro& t, int linhaPeca, int colunaPeca, char direcao, vector<vector<bool>>& bloqueada, vector<char>& solucao) {
    
    //os dest é onde o vazio precisa estar antes da alteração 
    int destL = linhaPeca;
    int destC = colunaPeca;
    char contraria = 'C';

    //direção é onde a peça deve andar 
    //contraria é quando a peça e o vazio trocam de posição
    if (direcao == 'C') {
        destL--;
        contraria = 'B';
    }
    if (direcao == 'B') {
        destL++;
        contraria = 'C';
    }
    if (direcao == 'E') {
        destC--;
        contraria = 'D';
    }
    if (direcao == 'D') {
        destC++;
        contraria = 'E';
    }

    // bloqueia a casa da peça, para o vazio não empurrá-la sem querer
    bloqueada[linhaPeca][colunaPeca] = true;

    // leva o vazio até a casa de destino
    vector<char> caminho = caminhoDoVazio(t, destL, destC, bloqueada);
    executar(t, caminho, solucao);

    // libera a casa da peça de novo
    bloqueada[linhaPeca][colunaPeca] = false;

    // o vazio anda na direção contrária e troca com a peça
    vector<char> empurrao;
    empurrao.push_back(contraria);
    executar(t, empurrao, solucao);
}

//usaremos varias vezes a função empurrarPeca para primeiro alinhar na coluna certa e depois na linha certa
void levarPeca(Tabuleiro& t, int peca, int alvoL, int alvoC, vector<vector<bool>>& bloqueada, vector<char>& solucao) {
    int l, c;
    acharPeca(t, peca, l, c);

    //alinha a coluna (anda para esquerda ou direita)
    while (c != alvoC) {
        if (c < alvoC) {
            empurrarPeca(t, l, c, 'D', bloqueada, solucao);
            c++;
        } else {
            empurrarPeca(t, l, c, 'E', bloqueada, solucao);
            c--;
        }
    }

    //alinha a linha (anda para cima ou para baixo)
    while (l != alvoL) {
        if (l < alvoL) {
            empurrarPeca(t, l, c, 'B', bloqueada, solucao);
            l++;
        } else {
            empurrarPeca(t, l, c, 'C', bloqueada, solucao);
            l--;
        }
    }
}

//vamos usar as funções para resolver uma linha 
void arrumarLinha(Tabuleiro& t, int r, vector<vector<bool>>& bloqueada, vector<char>& solucao) {
    int n = t.getN();

    //arruma as peças da esquerda, até a antepenúltima coluna
    for (int c = 0; c < n - 2; c++) {
        int peca = r * n + c + 1;
        levarPeca(t, peca, r, c, bloqueada, solucao);
        bloqueada[r][c] = true;
    }

    int a = r * n + (n - 2) + 1;
    int b = r * n + (n - 1) + 1;

    //se as duas já estão certas, só trava e termina
    int la, ca, lb, cb;
    acharPeca(t, a, la, ca);
    acharPeca(t, b, lb, cb);
    if (la == r && ca == n - 2 && lb == r && cb == n - 1) {
        bloqueada[r][n - 2] = true;
        bloqueada[r][n - 1] = true;
        return;
    }

    //leva a b para o lugar da a
    levarPeca(t, b, r, n - 2, bloqueada, solucao);
    bloqueada[r][n - 2] = true;

    //se a a ficou presa no canto, empurra para baixo pra sair
    int l, c;
    acharPeca(t, a, l, c);
    if (l == r && c == n - 1) {
        empurrarPeca(t, l, c, 'B', bloqueada, solucao);
    }

        //procura a "a" de novo (caso se o passo 4 mexeu ela)
    acharPeca(t, a, l, c);

    // vazio preso no canto, com a "a" embaixo e a "b" travada ao lado
    if (l == r + 1 && c == n - 1 &&
        t.getLinhaVazio() == r && t.getColunaVazio() == n - 1) {
        // sequência que destrava e já deixa tudo pronto para o E e o B
        string seq = "EBBDCECDBBECDC";
        vector<char> destrava;
        for (int i = 0; i < seq.size(); i++) {
            destrava.push_back(seq[i]);
        }
        executar(t, destrava, solucao);
        bloqueada[r + 1][n - 2] = true;
    } else {
        //leva a a para baixo da b
        levarPeca(t, a, r + 1, n - 2, bloqueada, solucao);
        bloqueada[r + 1][n - 2] = true;

        // leva o vazio para o canto
        vector<char> caminho = caminhoDoVazio(t, r, n - 1, bloqueada);
        executar(t, caminho, solucao);
    }

    vector<char> fim;
    fim.push_back('E');
    fim.push_back('B');
    executar(t, fim, solucao);

    //se a linha está pronta, trava as duas últimas e libera a casa auxiliar
    bloqueada[r + 1][n - 2] = false;
    bloqueada[r][n - 1] = true;
}

vector<char> resolverCamadas(const Tabuleiro& inicial) {
    Tabuleiro t = inicial;
    int n = t.getN();
    vector<char> solucao;
    vector<vector<bool>> bloqueada(n, vector<bool>(n, false));

    for (int r = 0; r <= n - 4; r++) {
        arrumarLinha(t, r, bloqueada, solucao);
    }
    for (int c = 0; c <= n - 4; c++) {
        arrumarColuna(t, c, bloqueada, solucao);
    }
    resolverCanto(t, solucao);

    return solucao;
}


//é a mesma função de levar peça , mas com os whiles trocdos de ordem
void levarPecaVertical(Tabuleiro& t, int peca, int alvoL, int alvoC,
                       vector<vector<bool>>& bloqueada, vector<char>& solucao) {
    int l, c;
    acharPeca(t, peca, l, c);

    //alinha a linha primeiro
    while (l != alvoL) {
        if (l < alvoL) {
            empurrarPeca(t, l, c, 'B', bloqueada, solucao);
            l++;
        } else {
            empurrarPeca(t, l, c, 'C', bloqueada, solucao);
            l--;
        }
    }

    //depois alinha a coluna
    while (c != alvoC) {
        if (c < alvoC) {
            empurrarPeca(t, l, c, 'D', bloqueada, solucao);
            c++;
        } else {
            empurrarPeca(t, l, c, 'E', bloqueada, solucao);
            c--;
        }
    }
}

//literalmente o arrumarLinhas so que espelhado
void arrumarColuna(Tabuleiro& t, int c, vector<vector<bool>>& bloqueada,
                   vector<char>& solucao) {
    int n = t.getN();
    int topo = n - 3;

    //arruma as peças de cima, até a antepenúltima linha
    for (int i = topo; i < n - 2; i++) {
        int peca = i * n + c + 1;
        levarPecaVertical(t, peca, i, c, bloqueada, solucao);
        bloqueada[i][c] = true;
    }

    int a = (n - 2) * n + c + 1;
    int b = (n - 1) * n + c + 1;

    // 2. se as duas já estão certas, só trava e termina
    int la, ca, lb, cb;
    acharPeca(t, a, la, ca);
    acharPeca(t, b, lb, cb);
    if (la == n - 2 && ca == c && lb == n - 1 && cb == c) {
        bloqueada[n - 2][c] = true;
        bloqueada[n - 1][c] = true;
        return;
    }

    // 3. leva a b para o lugar da a
    levarPecaVertical(t, b, n - 2, c, bloqueada, solucao);
    bloqueada[n - 2][c] = true;

    // 4. se a a ficou presa no canto de baixo, empurra para a direita
    int l, cc;
    acharPeca(t, a, l, cc);
    if (l == n - 1 && cc == c) {
        empurrarPeca(t, l, cc, 'D', bloqueada, solucao);
    }

    // 5. procura a "a" de novo e trata o caso do vazio preso
    acharPeca(t, a, l, cc);
    if (l == n - 1 && cc == c + 1 &&
        t.getLinhaVazio() == n - 1 && t.getColunaVazio() == c) {
        string seq = "CDDBECEBDDCEBE";
        vector<char> destrava;
        for (int i = 0; i < seq.size(); i++) {
            destrava.push_back(seq[i]);
        }
        executar(t, destrava, solucao);
        bloqueada[n - 2][c + 1] = true;
    } else {
        levarPecaVertical(t, a, n - 2, c + 1, bloqueada, solucao);
        bloqueada[n - 2][c + 1] = true;

        vector<char> caminho = caminhoDoVazio(t, n - 1, c, bloqueada);
        executar(t, caminho, solucao);
    }

    // 6. os dois movimentos finais
    vector<char> fim;
    fim.push_back('C');
    fim.push_back('D');
    executar(t, fim, solucao);

    // 7. trava a coluna e libera a casa auxiliar
    bloqueada[n - 2][c + 1] = false;
    bloqueada[n - 1][c] = true;
}

//a ultima função vai resolver o 3x3 igual faziamos antes
void resolverCanto(Tabuleiro& t, vector<char>& solucao) {
    int n = t.getN();

    //copia os 9 números do canto para uma string
    string inicio = "";
    for (int i = n - 3; i < n; i++) {
        for (int j = n - 3; j < n; j++) {
            inicio = inicio + char(t.getPeca(i, j));
        }
    }

    //monta o estado final com números em ordem crescente e o vazio por ultimo
    vector<int> ordem;
    for (int k = 0; k < 9; k++) {
        ordem.push_back(inicio[k]);
    }
    sort(ordem.begin(), ordem.end());
    ordem.erase(ordem.begin());
    ordem.push_back(0);

    string meta = "";
    for (int k = 0; k < 9; k++) {
        meta = meta + char(ordem[k]);
    }

    //se o canto ja ta arrumado nn precisa fazer nada
    if (inicio == meta) {
        return;
    }

    //mesma ideia do BFS la de cima, só que agora dentro do 3x3
    //a chave é o texto do canto, e guardamos o pai e o movimento q usamos pra chegar nele
    unordered_map<string, pair<string, char>> veioDe;
    queue<string> fila;

    //o inicio é a raiz, então nn tem pai nem movimento
    veioDe[inicio] = make_pair(string(""), ' ');
    fila.push(inicio);

    char letras[4] = {'C', 'B', 'E', 'D'};
    int difL[4] = {-1, 1, 0, 0};
    int difC[4] = {0, 0, -1, 1};
    bool achou = false;

    //enquanto tiver coisa na fila e nn achou a meta, continua
    while (!fila.empty() && !achou) {
        string atual = fila.front();
        fila.pop();

        //procura o vazio (o numero 0) dentro do 3x3
        int pos = atual.find(char(0));
        int l = pos / 3;
        int c = pos % 3;

        //testa as 4 direções do vazio
        for (int k = 0; k < 4; k++) {
            int nl = l + difL[k];
            int nc = c + difC[k];

            //se sair do 3x3 pula essa direção
            if (nl < 0 || nl >= 3 || nc < 0 || nc >= 3) {
                continue;
            }

            //copia o estado e troca o vazio com a peça do lado
            string vizinho = atual;
            swap(vizinho[pos], vizinho[nl * 3 + nc]);

            //se ja passou por esse estado nn volta nele
            if (veioDe.count(vizinho) > 0) {
                continue;
            }

            //anota de onde veio e coloca na fila pra verificar depois
            veioDe[vizinho] = make_pair(atual, letras[k]);
            fila.push(vizinho);

            //se chegou no estado final, pode parar
            if (vizinho == meta) {
                achou = true;
                break;
            }
        }
    }

    //se nn achou nada (nn deveria acontecer) so sai da função
    if (!achou) {
        return;
    }

    //volta pelos pais da meta até o inicio pra montar o caminho
    vector<char> caminho;
    string cur = meta;
    while (cur != inicio) {
        caminho.push_back(veioDe[cur].second);
        cur = veioDe[cur].first;
    }

    //o caminho ta de trás pra frente, então inverte
    reverse(caminho.begin(), caminho.end());

    //faz os movimentos no tabuleiro de verdade e salva na solução
    executar(t, caminho, solucao);
}

vector<char> resolverQualquer(const Tabuleiro& inicial) {
    if (inicial.getN() <= 3) {
        return resolver(inicial);
    }
    return resolverCamadas(inicial);
}