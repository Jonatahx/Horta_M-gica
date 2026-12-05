/*
 * HORTA MAGICA
 * Contexto: voce herdou uma horta encantada com 6 canteiros.
 * Objetivo: juntar 100 moedas em ate 12 dias.
 * Regras:
 *  - Cada dia voce tem 3 de energia. Plantar, regar e colher gastam 1.
 *  - Plantar custa moedas (semente). Colher rende moedas.
 *  - Passar o dia faz todas as plantas crescerem 1 dia e recupera a energia.
 *  - Regar acelera a planta: ela cresce 1 dia extra.
 */
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define L 2          // linhas da horta
#define C 3          // colunas da horta
#define META 100     // moedas para vencer
#define DIAS 12      // prazo em dias

// Struct: agrupa os dados de cada tipo de planta.
typedef struct {
    char nome[20];
    int dias;    // dias para crescer
    int custo;   // preco da semente
    int preco;   // valor da colheita
} Planta;

// Struct: guarda a situacao do jogador.
typedef struct {
    int moedas, dia, energia;
} Estado;

// Le um inteiro entre minimo e maximo, repetindo ate ser valido.
int lerOpcao(int minimo, int maximo) {
    int n, r, c;
    while (1) {
        r = scanf("%d", &n);
        if (r == EOF) exit(0);
        while ((c = getchar()) != '\n' && c != EOF) { }  // limpa a linha
        if (r == 1 && n >= minimo && n <= maximo) return n;
        printf("Entrada invalida! Digite de %d a %d: ", minimo, maximo);
    }
}

// Mostra a horta: tipo[][] = planta (0 = vazio), dias[][] = dias restantes.
void mostrarHorta(int tipo[L][C], int dias[L][C], Planta p[]) {
    int i, j;
    printf("\n--- HORTA ---\n");
    for (i = 0; i < L; i++) {
        for (j = 0; j < C; j++) {
            printf("%d) ", i * C + j + 1);
            if (tipo[i][j] == 0)
                printf("%-18s", "vazio");
            else if (dias[i][j] == 0)
                printf("%-9s PRONTO!  ", p[tipo[i][j] - 1].nome);
            else
                printf("%-9s faltam %d ", p[tipo[i][j] - 1].nome, dias[i][j]);
        }
        printf("\n");
    }
}

// Planta: 'p' e passado por VALOR (copia); 'e' por ENDERECO (altera o original).
void plantar(int tipo[L][C], int dias[L][C], Planta p, int idx, int local, Estado *e) {
    int i = local / C, j = local % C;
    if (tipo[i][j] != 0)
        printf("Canteiro ocupado!\n");
    else if (e->moedas < p.custo)
        printf("Moedas insuficientes para a semente.\n");
    else {
        tipo[i][j] = idx;
        dias[i][j] = p.dias;
        e->moedas -= p.custo;
        e->energia--;
        printf("%s plantado(a)!\n", p.nome);
    }
}

// Rega um canteiro: a planta cresce 1 dia extra.
void regar(int tipo[L][C], int dias[L][C], int local, Estado *e) {
    int i = local / C, j = local % C;
    if (tipo[i][j] == 0)
        printf("Nada plantado aqui.\n");
    else if (dias[i][j] == 0)
        printf("Ja esta pronto, nao precisa regar.\n");
    else {
        dias[i][j]--;
        e->energia--;
        printf("Regado! Cresceu 1 dia extra.\n");
    }
}

// Colhe um canteiro pronto e recebe as moedas.
void colher(int tipo[L][C], int dias[L][C], Planta p[], int local, Estado *e) {
    int i = local / C, j = local % C;
    if (tipo[i][j] == 0)
        printf("Nada plantado aqui.\n");
    else if (dias[i][j] > 0)
        printf("Ainda nao esta pronto.\n");
    else {
        e->moedas += p[tipo[i][j] - 1].preco;
        printf("Colheu %s: +%d moedas!\n", p[tipo[i][j] - 1].nome, p[tipo[i][j] - 1].preco);
        tipo[i][j] = 0;
        e->energia--;
    }
}

int main(void) {
    // Vetor de structs: catalogo de plantas.
    Planta plantas[3] = {
        {"Tomate", 2, 2, 5},
        {"Cenoura", 3, 3, 9},
        {"Abobora", 5, 5, 18}
    };
    // Matrizes: tipo de planta e dias restantes em cada canteiro.
    int tipo[L][C] = {0}, dias[L][C] = {0};
    Estado e = {10, 1, 3};
    int op, k, i, j, escolha, local;
    system("cls");
    printf("Bem-vindo a HORTA MAGICA!\nJunte %d moedas em %d dias.\n", META, DIAS);

    do {
        printf("\n=== Dia %d/%d | Moedas: %d | Energia: %d ===\n", e.dia, DIAS, e.moedas, e.energia);
        printf("1 - Ver horta\n2 - Plantar\n3 - Regar\n4 - Colher\n5 - Passar o dia\n0 - Sair\nEscolha: ");
        op = lerOpcao(0, 5);

                switch (op) {
            case 1:
                system("cls");
                mostrarHorta(tipo, dias, plantas);
                break;
            case 2:
            case 3:
            case 4:
                system("cls");
                if (e.energia == 0) {
                    printf("Sem energia! Passe o dia.\n");
                    break;
                }
                if (op == 2) {
                    system("cls");
                    for (k = 0; k < 3; k++)
                        printf("%d - %s (semente %d, %d dias, vende %d)\n", k + 1,
                               plantas[k].nome, plantas[k].custo, plantas[k].dias, plantas[k].preco);
                    printf("Qual planta? ");
                    escolha = lerOpcao(1, 3);
                }
                mostrarHorta(tipo, dias, plantas);
                printf("Qual canteiro (1 a 6)? ");
                local = lerOpcao(1, L * C) - 1;

                switch (op) {
                    case 2: plantar(tipo, dias, plantas[escolha - 1], escolha, local, &e); break;
                    case 3: regar(tipo, dias, local, &e); break;
                    case 4: colher(tipo, dias, plantas, local, &e); break;
                }
                break;
                
            case 5:
                // Todas as plantas crescem 1 dia.
                for (i = 0; i < L; i++)
                    for (j = 0; j < C; j++)
                        if (tipo[i][j] != 0 && dias[i][j] > 0) dias[i][j]--;
                e.dia++;
                e.energia = 3;
                break;
        }
    } while (op != 0 && e.moedas < META && e.dia <= DIAS);

    if (e.moedas >= META)
        printf("\nPARABENS! Voce juntou %d moedas e salvou a horta!\n", e.moedas);
    else if (op != 0)
        printf("\nO tempo acabou com %d moedas. A horta murchou...\n", e.moedas);
    else
        printf("\nJogo encerrado.\n");
    return 0;
}
