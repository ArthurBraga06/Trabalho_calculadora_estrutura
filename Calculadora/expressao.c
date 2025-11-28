#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "expressao.h"

#define MAX_TOKENS 256
#define TAM_EXPR   512
#define PI 3.1415927f

typedef struct {
    float Dados[MAX_TOKENS];
    int Topo;
} PilhaFloat;

void InicializarPilhaFloat(PilhaFloat *P) {
    P->Topo = 0;
}

int PilhaFloatVazia(PilhaFloat *P) {
    return (P->Topo == 0);
}

int EmpilharFloat(PilhaFloat *P, float X) {
    if (P->Topo == MAX_TOKENS) return 0;
    P->Dados[P->Topo] = X;
    P->Topo++;
    return 1;
}

int DesempilharFloat(PilhaFloat *P, float *X) {
    if (PilhaFloatVazia(P)) return 0;
    P->Topo--;
    *X = P->Dados[P->Topo];
    return 1;
}

typedef struct {
    char Expr[TAM_EXPR];  
    int Prioridade;       
} ItemExpr;

typedef struct {
    ItemExpr Dados[MAX_TOKENS];
    int Topo;
} PilhaExpr;

void InicializarPilhaExpr(PilhaExpr *P) {
    P->Topo = 0;
}

int PilhaExprVazia(PilhaExpr *P) {
    return (P->Topo == 0);
}

int EmpilharExpr(PilhaExpr *P, ItemExpr X) {
    if (P->Topo == MAX_TOKENS) return 0;
    P->Dados[P->Topo] = X;
    P->Topo++;
    return 1;
}

int DesempilharExpr(PilhaExpr *P, ItemExpr *X) {
    if (PilhaExprVazia(P)) return 0;
    P->Topo--;
    *X = P->Dados[P->Topo];
    return 1;
}

int EhNumero(char *Tok) {
    int i = 0;
    int TemDigito = 0;

    if (Tok[0] == '\0') return 0;

    if (Tok[i] == '-') i++;

    while (Tok[i] != '\0') {
        if ((Tok[i] >= '0' && Tok[i] <= '9') || Tok[i] == '.') {
            TemDigito = 1;
        } else {
            return 0;
        }
        i++;
    }

    return TemDigito;
}

int EhFuncao(char *Tok) {
    if (strcmp(Tok, "sen")  == 0) return 1;
    if (strcmp(Tok, "cos")  == 0) return 1;
    if (strcmp(Tok, "tg")   == 0) return 1;
    if (strcmp(Tok, "log")  == 0) return 1;
    if (strcmp(Tok, "raiz") == 0) return 1;
    return 0;
}

int EhOperador(char *Tok) {
    if (Tok[0] == '\0' || Tok[1] != '\0') return 0;

    if (Tok[0] == '+') return 1;
    if (Tok[0] == '-') return 1;
    if (Tok[0] == '*') return 1;
    if (Tok[0] == '/') return 1;
    if (Tok[0] == '%') return 1;
    if (Tok[0] == '^') return 1;

    return 0;
}

int PrioridadeOperador(char Op) {
    if (Op == '+' || Op == '-') return 1;
    if (Op == '*' || Op == '/' || Op == '%') return 2;
    if (Op == '^') return 3;
    return 0;
}

float getValorPosFixa(char *StrPosFixa) {
    PilhaFloat P;
    char Copia[TAM_EXPR];
    char *Tok;
    float A, B, R;

    InicializarPilhaFloat(&P);

    strncpy(Copia, StrPosFixa, TAM_EXPR - 1);
    Copia[TAM_EXPR - 1] = '\0';

    Tok = strtok(Copia, " \t\r\n");

    while (Tok != NULL) {

        if (EhNumero(Tok)) {

            float Val = (float)atof(Tok);
            if (!EmpilharFloat(&P, Val)) return 0.0f;

        } else if (EhFuncao(Tok)) {

            if (!DesempilharFloat(&P, &A)) return 0.0f;

            if (strcmp(Tok, "sen") == 0) {
                R = (float)sin(A * PI / 180.0f);
            } else if (strcmp(Tok, "cos") == 0) {
                R = (float)cos(A * PI / 180.0f);
            } else if (strcmp(Tok, "tg") == 0) {
                R = (float)tan(A * PI / 180.0f);
            } else if (strcmp(Tok, "log") == 0) {
                if (A <= 0.0f) return 0.0f;
                R = (float)log10(A);
            } else { 
                if (A < 0.0f) return 0.0f;
                R = (float)sqrt(A);
            }

            if (!EmpilharFloat(&P, R)) return 0.0f;

        } else if (EhOperador(Tok)) {

            if (!DesempilharFloat(&P, &B)) return 0.0f;
            if (!DesempilharFloat(&P, &A)) return 0.0f;

            switch (Tok[0]) {
                case '+': R = A + B; break;
                case '-': R = A - B; break;
                case '*': R = A * B; break;
                case '/':
                    if (B == 0.0f) return 0.0f;
                    R = A / B;
                    break;
                case '%':
                    if ((int)B == 0) return 0.0f;
                    R = (float)((int)A % (int)B);
                    break;
                case '^':
                    R = (float)pow(A, B);
                    break;
                default:
                    return 0.0f;
            }

            if (!EmpilharFloat(&P, R)) return 0.0f;

        } else {
            return 0.0f;
        }

        Tok = strtok(NULL, " \t\r\n");
    }

    if (P.Topo != 1) return 0.0f;

    DesempilharFloat(&P, &R);
    return R;
}

char * getFormaInFixa(char *StrPosFixa) {
    static char Resultado[TAM_EXPR];

    PilhaExpr P;
    char Copia[TAM_EXPR];
    char *Tok;

    InicializarPilhaExpr(&P);

    strncpy(Copia, StrPosFixa, TAM_EXPR - 1);
    Copia[TAM_EXPR - 1] = '\0';

    Tok = strtok(Copia, " \t\r\n");

    while (Tok != NULL) {

        if (EhNumero(Tok)) {

            ItemExpr I;
            strncpy(I.Expr, Tok, TAM_EXPR - 1);
            I.Expr[TAM_EXPR - 1] = '\0';
            I.Prioridade = 4;      
            if (!EmpilharExpr(&P, I)) return NULL;

        } else if (EhFuncao(Tok)) {

            ItemExpr A;
            ItemExpr I;

            if (!DesempilharExpr(&P, &A)) return NULL;

            snprintf(I.Expr, TAM_EXPR, "%s(%s)", Tok, A.Expr);
            I.Prioridade = 4;

            if (!EmpilharExpr(&P, I)) return NULL;

        } else if (EhOperador(Tok)) {

            ItemExpr B, A;
            ItemExpr I;
            int PriorOp = PrioridadeOperador(Tok[0]);

            if (!DesempilharExpr(&P, &B)) return NULL;
            if (!DesempilharExpr(&P, &A)) return NULL;

            char ExprA[TAM_EXPR];
            char ExprB[TAM_EXPR];

            strcpy(ExprA, A.Expr);
            strcpy(ExprB, B.Expr);

            if (A.Prioridade < PriorOp) {
                char Temp[TAM_EXPR];
                snprintf(Temp, TAM_EXPR, "(%s)", ExprA);
                strncpy(ExprA, Temp, TAM_EXPR - 1);
                ExprA[TAM_EXPR - 1] = '\0';
            }

            if (B.Prioridade < PriorOp ||
               (Tok[0] == '^' && B.Prioridade == PriorOp)) {
                char Temp[TAM_EXPR];
                snprintf(Temp, TAM_EXPR, "(%s)", ExprB);
                strncpy(ExprB, Temp, TAM_EXPR - 1);
                ExprB[TAM_EXPR - 1] = '\0';
            }

            snprintf(I.Expr, TAM_EXPR, "%s%c%s", ExprA, Tok[0], ExprB);
            I.Prioridade = PriorOp;

            if (!EmpilharExpr(&P, I)) return NULL;

        } else {
            return NULL;
        }

        Tok = strtok(NULL, " \t\r\n");
    }

    if (P.Topo != 1) return NULL;

    {
        ItemExpr Final;
        DesempilharExpr(&P, &Final);
        strncpy(Resultado, Final.Expr, TAM_EXPR - 1);
        Resultado[TAM_EXPR - 1] = '\0';
        return Resultado;
    }
}
