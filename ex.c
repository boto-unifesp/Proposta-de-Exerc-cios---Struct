#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char nome[30];
    int RA;
    float notas[3];
    int frequencia;
} Aluno;

void imprimeMenu();
int buscaRA(Aluno[], int, int);
void insereAluno(Aluno[], int, int);
void imprimeTurma(Aluno[], int);
void buscaEImprimeAluno(Aluno[], int);
int removeAluno(Aluno[], int);

int main() {
    Aluno turmaLP[50];
    int op, n = 0, RA;

    do {
        system("cls");
        imprimeMenu();
        scanf("%d", &op);
        
        switch(op) {
            case 1:
                if(n == 50) {
                    printf("\nTurma Lotada.\n");
                } else {
                    printf("RA: ");
                    scanf("%d", &RA);
                    if(buscaRA(turmaLP, n, RA) == -1) {
                        insereAluno(turmaLP, n, RA);
                        n++;
                    } else {
                        printf("\nRA já existe!\n");
                    }
                }
                break;
                
            case 2:
                if(n == 0) {
                    printf("\nTurma Vazia!\n");
                } else {
                    imprimeTurma(turmaLP, n);
                }
                break;
                
            case 3:
                if(n == 0) {
                    printf("\nTurma Vazia!\n");
                } else {
                    buscaEImprimeAluno(turmaLP, n);
                }
                break;
                
            case 4:
                if(n == 0) {
                    printf("\nTurma Vazia!\n");
                } else {
                    if(removeAluno(turmaLP, n)) {
                        n--; 
                    }
                }
                break;
                
            case 5:
                printf("\nTchau!\n");
                break;
                
            default:
                printf("\nOpção inválida!\n");
        }
    } while(op != 5);
    
    return 0;
}

void imprimeMenu() {
    printf("\n");
    printf("\nMenu:");
    printf("\n1 - Insere Aluno");
    printf("\n2 - Imprime Turma");
    printf("\n3 - Busca Aluno por RA");
    printf("\n4 - Remove Aluno");
    printf("\n5 - Finalizar");
    printf("\nOpção: ");
}

int buscaRA(Aluno turma[], int n, int RA) {
    for(int i = 0; i < n; i++) {
        if(RA == turma[i].RA)
            return i;
    }
    return -1;
}

void insereAluno(Aluno turma[], int n, int RA) {
    printf("Nome: ");
    getchar();
    fgets(turma[n].nome, sizeof(turma[n].nome), stdin);
    turma[n].nome[strlen(turma[n].nome)-1] = '\0';
    
    turma[n].RA = RA;
    for(int i = 0; i < 3; i++) {
        printf("Nota %d: ", i + 1);
        scanf("%f", &turma[n].notas[i]);
    }
    printf("Frequência: ");
    scanf("%d", &turma[n].frequencia);
    printf("\nAluno cadastrado com sucesso!\n");
}

void imprimeTurma(Aluno turma[], int n) {
    for(int i = 0; i < n; i++) {
        printf("\n Aluno %d", i + 1);
        printf("\nNome: %s", turma[i].nome);
        printf("\nRA: %d", turma[i].RA);
        for(int j = 0; j < 3; j++) {
            printf("\nNota %d: %.1f", j + 1, turma[i].notas[j]);
        }
        printf("\nFrequência: %d%%\n", turma[i].frequencia);
    }
}

void buscaEImprimeAluno(Aluno turma[], int n) {
    int RA, posicao;
    printf("Digite o RA para buscar: ");
    scanf("%d", &RA);
    
    posicao = buscaRA(turma, n, RA);
    
    if(posicao != -1) {
        printf("\n Aluno Encontrado");
        printf("\nNome: %s", turma[posicao].nome);
        printf("\nRA: %d", turma[posicao].RA);
        for(int j = 0; j < 3; j++) {
            printf("\nNota %d: %.1f", j + 1, turma[posicao].notas[j]);
        }
        printf("\nFrequência: %d%%\n", turma[posicao].frequencia);
    } else {
        printf("\nAluno com RA %d não encontrado.\n", RA);
    }
}

int removeAluno(Aluno turma[], int n) {
    int RA, posicao;
    printf("Digite o RA do aluno que deseja remover: ");
    scanf("%d", &RA);
    posicao = buscaRA(turma, n, RA);
    if(posicao != -1) {
        for(int i = posicao; i < n - 1; i++) {
            turma[i] = turma[i + 1]; 
        }
        printf("\nAluno removido com sucesso!\n");
        return 1;
    } else {
        printf("\nAluno com RA %d não encontrado.\n", RA);
        return 0;
    }
}