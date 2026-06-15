#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define ALUNOS_MAX 30

typedef struct{
    char nome[30];
    int RA;
    float notas[3];
    int frequencia;
}Aluno;

void imprimeMenu();
void insereAluno(Aluno[],int,int);
int buscaRA(Aluno[],int,int);
void imprimeTurma(Aluno[],int);
void removeAluno(Aluno[],int*,int);
void buscaImprime(Aluno[],int,int);

int main(){
    int op=0,RA;
    int n=0;
    Aluno turmaLP[ALUNOS_MAX];

    while (op!=5){
        system("clear");
        imprimeMenu();
        scanf("%d",&op);
        switch (op){
            case 1:
                if (n==ALUNOS_MAX){
                    printf("Turma com maximo de alunos suportados");
                    getchar();
                    getchar();
                }else{
                    printf("RA: ");
                    scanf("%d",&RA);
                    getchar();
                    if (buscaRA(turmaLP,n,RA)==-1){
                        insereAluno(turmaLP,n,RA);
                        n++;
                    } else {
                        printf("RA existente");
                        getchar();
                    }
                }
                break;

            case 2:
                if (n==0){
                    printf("Turma sem alunos");
                }
                else{
                    imprimeTurma(turmaLP,n);
                }
                break;

            case 3:
                if (n==0){
                    printf("Turma sem alunos");
                }else{
                    printf("RA para remover: ");
                    scanf("%d", &RA);
                    removeAluno(turmaLP,&n,RA);
                }
                getchar();
                getchar();
                break;

            case 4:
                printf("RA para buscar: ");
                scanf("%d",&RA);
                buscaImprime(turmaLP,n,RA);
                getchar();
                getchar();
                break;

            case 5:
                printf("Servico encerrado");
                break;

            default:
                printf("Opcao incorreta");
                getchar();
                getchar();
                break;
        }
    }
    return 0;
}

void imprimeMenu(){
    printf("\nMenu:");
    printf("\n1 - Inserir Aluno");
    printf("\n2 - Imprimir Turma");
    printf("\n3 - Remover Aluno");
    printf("\n4 - Buscar por RA");
    printf("\n5 - Sair");
    printf("\nOpcao: ");
}

void insereAluno(Aluno tLP[],int n,int RA){
    printf("\nNome: ");
    fgets(tLP[n].nome, sizeof(tLP[n].nome), stdin);
    tLP[n].nome[strcspn(tLP[n].nome, "\n")] = '\0';
    tLP[n].RA = RA;
    for (int i=0;i<3;i++){
        printf("Nota %d: ",i+1);
        scanf("%f",&tLP[n].notas[i]);
    }
    printf("Frequencia: ");
    scanf("%d",&tLP[n].frequencia);
}

int buscaRA(Aluno tLP[],int n,int RA){
    for (int i=0;i<n;i++){
        if (RA==tLP[i].RA){
            return i;
        }
    }
    return -1;
}

void imprimeTurma(Aluno tLP[],int n){
    for (int i=0;i<n;i++){
        printf("\n--- Aluno %d ---",i + 1);
        printf("\nNome     : %s",tLP[i].nome);
        printf("\nRA       : %d",tLP[i].RA);
        for (int j=0;j<3;j++){
            printf("\nNota %d   : %.1f", j + 1, tLP[i].notas[j]);
        }
        printf("\nPresenca : %d\n",tLP[i].frequencia);
    }
    printf("\nPressione Enter para continuar...");
    while (getchar() != '\n');
}

void removeAluno(Aluno tLP[],int *n,int RA){
    int idx=buscaRA(tLP,*n,RA);
    if (idx==-1){
        printf("RA não encontrado");
        return;
    }
    for (int i=idx;i<*n-1;i++){
        tLP[i] = tLP[i + 1];
    }
    (*n)--;
    printf("Aluno removido com sucesso");
}

void buscaImprime(Aluno tLP[],int n,int RA){
    int idx=buscaRA(tLP,n,RA);
    if (idx==-1){
        printf("Aluno nao encontrado");
        return;
    }    printf("\n--- Aluno encontrado ---");
    printf("\nNome     : %s",   tLP[idx].nome);
    printf("\nRA       : %d",   tLP[idx].RA);
    for (int j = 0; j < 3; j++){
        printf("\nNota %d   : %.1f", j + 1, tLP[idx].notas[j]);
    }
    printf("\nPresenca : %d\n", tLP[idx].frequencia);
}