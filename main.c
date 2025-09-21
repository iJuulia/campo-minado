#include <stdio.h>
#include <stdlib.h> // necessário para getchar(), system("clear") e exit(0)

// COMEÇO: Variáveis globais que vão ser usadas durante todo o código
int linhasTab, colunasTab;
int qtdMinas;
int tabuleiro[100][100]; // colunas e linhas definidas como 100 por ser o máximo
// FIM

int jogadas = 0; // variável que vai ser incrementada após cada jogada válida

void initJogada() {
    // COMEÇO: imprimir tabuleiro
    printf("\n\t ");
    for (int i = 0; i < colunasTab; i++) {
        printf(" %d", i + 1);
    }
    printf("\n");
    
    for (int i = 0; i < linhasTab; i++) {
        printf("\t%d", i + 1);
        for (int j = 0; j < colunasTab; j++) {
            if (tabuleiro[i][j] == 1) { // 1 significa que a posição foi revelada pelo usuário
                printf(" X");

            } else {
                printf(" O");
            }
        }
        printf("\n");
    }
    printf("\n");
    // FIM

    // A checagem fica aqui (e não no final da função) para que o tabuleiro final apareça
    if ((jogadas + qtdMinas) == (linhasTab * colunasTab)) {
        printf("\n###################################################\n");
        printf("## FIM DE JOGO! Parabéns, você não foi explodido 😄 ##");
        printf("\n###################################################\n");
        return;
    }

    printf("Insira uma coordenada para revelar: ");

    int linhaRevelada, colunaRevelada;
    scanf(" %dx%d", &linhaRevelada, &colunaRevelada);
    linhaRevelada--;
    colunaRevelada--;

    if (tabuleiro[linhaRevelada][colunaRevelada] == -1) {
        printf("BOOM, você foi explodido. Fim de jogo :(");
        return;

    } else if (tabuleiro[linhaRevelada][colunaRevelada] == 1) {
        printf("COORDENADA INVÁLIDA: A posição já foi revelada.\n");
        initJogada();

    } else if (linhaRevelada < 0 || colunaRevelada < 0 || linhaRevelada >= linhasTab || colunaRevelada >= colunasTab) { // ">=" porque o índice começa em 0
        printf("COORDENADA INVÁLIDA: Essa posição não existe.");
        initJogada();
        
    } else {
        // COMEÇO: checar minas ao redor da coordenada inserida
        tabuleiro[linhaRevelada][colunaRevelada] = 1;
        int qtdBombas = 0;
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (tabuleiro[linhaRevelada + i][colunaRevelada + j] == -1) {
                    qtdBombas++;
                }
            }
        }
        // FIM

        printf("Há %d bombas adjacentes à posição revelada.\n", qtdBombas);
        jogadas++;

        initJogada();
    } 
}

void initMinas() {
    printf("\nInsira a quantidade de minas (máximo de %d): ", linhasTab * colunasTab);
    scanf(" %d", &qtdMinas);

    if (qtdMinas > (linhasTab * colunasTab)) {
        printf("\nQUANTIDADE INVÁLIDA: Mais minas que espaços no tabuleiro.\n");
        initMinas();

    } else if (qtdMinas <= 0) {
        printf("\nQUANTIDADE INVÁLIDA: Não tem jogo se não tiver minas no tabuleiro.\n");
        initMinas();

    } else if (qtdMinas == (linhasTab * colunasTab)) {
        printf("\nQUANTIDADE INVÁLIDA: Não tem jogo se o tabuleiro for inteiro de minas.\n");
        initMinas();

    } else {
        for (int i = 1; i <= qtdMinas; i++) {
            int linhaMina, colunaMina;
            printf("Insira a coordenada da mina %d: ", i);
            scanf(" %dx%d", &linhaMina, &colunaMina);

            linhaMina--;
            colunaMina--;
            
            if (linhaMina < 0 || colunaMina < 0 || linhaMina >= linhasTab || colunaMina >= colunasTab) { // ">=" porque o índice começa em 0
                printf("COORDENADA INVÁLIDA: Posição não encontrada.\n");
                i--;

            } else if (tabuleiro[linhaMina][colunaMina] == -1) {
                printf("COORDENADA INVÁLIDA: Posição já preenchida.\n\n");
                i--;

            } else {
                tabuleiro[linhaMina][colunaMina] = -1;
            }
        }

        printf("As minas foram posicionadas. Limpando a tela...");
        getchar();
        system("clear"); // "clear" e não "cls" pois o jogo foi feito no gnu/linux

        printf("\n");
        initJogada();
    }
}

void initTabuleiro() {
    printf("Insira o tamanho do tabuleiro (mín 5x5, máx 100x100): ");
    scanf("%dx%d", &linhasTab, &colunasTab);

    if (linhasTab != colunasTab) {
        printf("\nTAMANHO INVÁLIDO: Linhas e colunas devem ser iguais.\n");
        initTabuleiro();

    } else if (linhasTab < 5) {
        printf("\nTAMANHO INVÁLIDO: Tabuleiro muito pequeno (mínimo de 5x5).\n");
        initTabuleiro();

    } else if (linhasTab > 100) {
        printf("\nTAMANHO INVÁLIDO: Tabuleiro muito grande (máximo de 100x100).\n");
        initTabuleiro();

    } else {
        // COMEÇO: Mostra o tabuleiro assim que o usuário insere o tamanho
        printf("\n ");
        for (int i = 0; i < colunasTab; i++) {
            printf(" %d", i + 1);
        }
        printf("\n");
        
        for (int i = 0; i < linhasTab; i++) {
            printf("%d", i + 1);
            for (int j = 0; j < colunasTab; j++) {
                tabuleiro[i][j] = 0; // 0 significa que não há minas na posição
                printf(" 0");
            }
            printf("\n");
        }
        // FIM

        initMinas();
    }
}

void entrada() {
    printf("\t####################\n");
    printf("\t### CAMPO MINADO ###\n");
    printf("\t####################\n\n");
}

int main() {
    entrada();
    initTabuleiro();
    
    return 0;
}