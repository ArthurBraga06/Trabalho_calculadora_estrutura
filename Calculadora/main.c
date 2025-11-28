#include <stdio.h>
#include <string.h>
#include "expressao.h"

#define MAX 512

int main(void) {
    char expr[MAX];

    printf("=== TESTE DA CALCULADORA (POS-FIXA) ===\n");
    printf("Digite expressões POS-FIXAS com tokens separados por espaço.\n");
    printf("Exemplo:  3 4 + 5 *\n");
    printf("Digite 'sair' para encerrar.\n\n");

    while (1) {
        printf("POS-FIXA> ");
        if (!fgets(expr, MAX, stdin)) break;

        expr[strcspn(expr, "\r\n")] = '\0'; 

        if (strcmp(expr, "sair") == 0) break;

        float valor = getValorPosFixa(expr);
        char *infixa = getFormaInFixa(expr);

        if (infixa == NULL) {
            printf("Expressão inválida!\n\n");
        } else {
            printf("INFIXA: %s\n", infixa);
            printf("VALOR : %.6f\n\n", valor);
        }
    }

    printf("Encerrando...\n");
    return 0;
}
