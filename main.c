#include <stdio.h>

#include "queue.h"

#define CHECKOUTS 3

static int menorFilaCurta(Queue *q[CHECKOUTS], int aberto[CHECKOUTS])
{
    int melhor = -1;

    for (int i = 0; i < CHECKOUTS; i++) {
        if (!aberto[i]) {
            continue;
        }
        if (melhor == -1 || q_size(q[i]) < q_size(q[melhor])) {
            melhor = i;
        }
    }
    return melhor;
}

int main(void)
{
    FILE *events = fopen("events.txt", "r");
    if (events == NULL) {
        fprintf(stderr, "Nao foi possivel abrir events.txt\n");
        return 1;
    }

    Queue *q[CHECKOUTS];
    int aberto[CHECKOUTS];
    for (int i = 0; i < CHECKOUTS; i++) {
        q[i] = q_create();
        aberto[i] = 1;
    }

    char linha[256];
    int senha, caixa;
    while (fgets(linha, sizeof linha, events) != NULL) {
        char op = linha[0];

        if (op == 'C' && sscanf(linha, "C %d", &senha) == 1) {
            int destino = menorFilaCurta(q, aberto);
            q_enqueue(q[destino], senha);
            printf("Cliente %d -> caixa %d\n", senha, destino);

        } else if (op == 'A') {
            for (int i = 0; i < CHECKOUTS; i++) {
                if (aberto[i] && q_size(q[i]) > 0) {
                    printf("Caixa %d atende %d\n", i, q_dequeue(q[i]));
                }
            }

        } else if (op == 'F' && sscanf(linha, "F %d", &caixa) == 1) {
            aberto[caixa] = 0;
            printf("Caixa %d fechado\n", caixa);

            int n = q_size(q[caixa]);
            for (int k = 0; k < n; k++) {
                senha = q_dequeue(q[caixa]);
                int destino = menorFilaCurta(q, aberto);
                q_enqueue(q[destino], senha);
                printf("Cliente %d -> caixa %d\n", senha, destino);
            }
        }
    }
    fclose(events);

    printf("situação final\n");
    for (int i = 0; i < CHECKOUTS; i++) {
        printf("Caixa %d: ", i);
        if (!aberto[i]) {
            printf("fechado");
        } else if (q_size(q[i]) == 0) {
            printf("vazio");
        } else {
            // Para listar sem acessar a struct: retira e recoloca cada senha,
            // mantendo a ordem (o tamanho e lido antes do loop).
            int n = q_size(q[i]);
            for (int k = 0; k < n; k++) {
                senha = q_dequeue(q[i]);
                printf("%d%s", senha, k + 1 == n ? "" : " ");
                q_enqueue(q[i], senha);
            }
        }
        printf("\n");
    }

    for (int i = 0; i < CHECKOUTS; i++) {
        q_free(q[i]);
    }

    return 0;
}
