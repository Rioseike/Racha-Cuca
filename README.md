# Racha Cuca em C++

![Demonstração do Racha Cuca se resolvendo sozinho](docs/demo.gif)

Quebra-cabeça deslizante (o clássico "Racha Cuca", ou 15-puzzle) que **embaralha e se resolve sozinho**, de **2x2 até 6x6**. Você escolhe o tamanho, uma imagem, e o programa corta a imagem em peças, embaralha e mostra a solução passo a passo numa janela.

Trabalho feito em dupla para a disciplina de Algoritmos e Estruturas de Dados (UFV).

## O que o programa faz

- Aceita tabuleiros de **2x2 a 6x6**.
- Embaralha com uma **semente** (o mesmo número sempre gera o mesmo embaralhamento).
- Embaralha só com movimentos válidos, então **todo tabuleiro tem solução**.
- Corta qualquer imagem PNG, JPG ou BMP em peças.
- Calcula a solução e a mostra numa janela, passo a passo ou em animação.

## Jogar sem compilar (Windows)

Não precisa instalar nada:

1. Baixe o [RachaCuca-v1.0-Windows.zip](https://github.com/Rioseike/Racha-Cuca/releases/download/v1.0/RachaCuca-v1.0-Windows.zip)
2. Clique com o botão direito no arquivo e escolha **Extrair tudo**
3. Dê dois cliques em `JOGAR.bat`

Todas as versões ficam na página de [Releases](https://github.com/Rioseike/Racha-Cuca/releases). Se o Windows avisar "O Windows protegeu seu computador", clique em **Mais informações** e depois em **Executar assim mesmo**.

## Como a solução é calculada

O programa escolhe o método pelo tamanho do tabuleiro:

```
resolverQualquer
   │
   ├─ N de 2 a 3  →  BFS (busca em largura)
   │                 Testa os caminhos do mais curto ao mais longo e
   │                 guarda os tabuleiros já vistos numa tabela hash.
   │                 Resultado: solução com o MENOR número de movimentos.
   │
   └─ N de 4 a 6  →  Método por camadas
                     Arruma uma linha, trava, arruma uma coluna, trava,
                     e assim por diante. No fim sobra um canto 3x3,
                     resolvido por BFS.
                     Rápido, mas a solução não é a mais curta.
```

Por que dois métodos? A BFS garante a melhor solução, mas guarda todos os tabuleiros que visita, e a quantidade cresce muito rápido com o tamanho. Acima do 3x3 isso não cabe na memória, então entra o método por camadas.

Os movimentos são sempre os do **espaço vazio**: `C` (cima), `B` (baixo), `E` (esquerda) e `D` (direita).

## Como compilar e rodar

Precisa do `g++` e da biblioteca **SFML 2.6** (a versão 3 não funciona com este código).

**Windows (MSYS2, terminal UCRT64):**

```
pacman -U https://repo.msys2.org/mingw/ucrt64/mingw-w64-ucrt-x86_64-sfml-2.6.1-1-any.pkg.tar.zst
```

**Linux (Ubuntu/Debian):**

```
sudo apt install libsfml-dev
```

Depois, na pasta do projeto:

```
cd code
g++ main_imagem.cpp tabuleiro.cpp solucionador.cpp imagem.cpp fatias.cpp tela.cpp -o ../racha.exe -lsfml-graphics -lsfml-window -lsfml-system
cd ..
```

Para rodar (no Linux, use `./racha.exe`):

```
.\racha.exe
```

O programa pergunta três coisas: o **N** (2 a 6), a **semente** (um número inteiro) e o **caminho da imagem** (por exemplo `foto.png`).

Se no Windows aparecer erro de DLL não encontrada, adicione a pasta `C:\msys64\ucrt64\bin` ao PATH.

## Controles da janela

| Tecla | Ação |
|---|---|
| `→` ou `Espaço` | avança um passo |
| `←` | volta um passo |
| `A` | liga e desliga a animação automática |
| `Esc` | fecha |

O título da janela mostra o andamento (`passo 12/40`) e avisa quando o quebra-cabeça está resolvido.

## Estrutura do projeto

```
code/
├── tabuleiro.h / .cpp     o tabuleiro: matriz, movimentos, embaralhamento, validações
├── solucionador.h / .cpp  os métodos de resolução (BFS e camadas)
├── imagem.h / .cpp        carrega a imagem e corta em peças
├── fatias.h / .cpp        divide os pixels em fatias quase iguais
├── tela.h / .cpp          a janela e a animação (SFML)
└── main_imagem.cpp        programa principal: lê os dados e junta tudo
docs/
└── demo.gif               demonstração
```

## Autores

| Autor | Parte |
|---|---|
| **Eike Prestia Lemos Rios** ([@Rioseike](https://github.com/Rioseike)) | Back end: tabuleiro, embaralhamento e resolvedor |
| **João Pedro Garcia Parra** ([@jooaoz](https://github.com/jooaoz)) | Front end: janela, leitura e corte da imagem |