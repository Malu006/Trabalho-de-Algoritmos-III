#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct nodo{
    char nome[50];
    char tipo; // pasta (p) ou arquivo (a)
    struct nodo *esq;
    struct nodo *dir;
} Nodo;

typedef struct pilha{
    Nodo *p;
    struct pilha* prox;
} Pilha;

typedef struct fila{
    Nodo *p;
    struct fila* prox;
} Fila;

Nodo* criarNodo(char nome[], char tipo){
    Nodo *p = (Nodo*)malloc(sizeof(Nodo));
    strcpy(p->nome, nome);
    p->tipo = tipo;
    p->esq = NULL;
    p->dir = NULL;
    return p;
}

void inserirPasta_Arquivo(Nodo *atual, char n[], char tipo){
    Nodo *novo = criarNodo(n, tipo);

    if (!atual) return;

    if(!atual->esq){
        atual->esq = novo;
    } else {
        Nodo *aux = atual->esq;
        while(aux->dir)
            aux = aux->dir;
        aux->dir = novo;
    }
}

Pilha* empilhar(Nodo* no, Pilha* topo){
    Pilha* aux = (Pilha*)malloc(sizeof(Pilha));
    aux->p = no;
    aux->prox = topo;
    return aux;
}

Pilha* desempilhar(Pilha* topo){
    if(topo){
        Pilha* aux = topo;
        topo = topo->prox;
        free(aux);
    }
    return topo;
}

void navergaEntrePastas(Nodo *atual, char n[], Pilha* topo, Nodo* raiz){
    if(strcmp(n, atual->esq) == 0){ // verifica se é igual ao filho da esquerda
        topo = empilhar(atual, topo);
        atual = atual->esq; // navega para a esquerda
    }else if(strcmp(n, atual->dir) == 0){ // verifica se é igual ao filho da direita
        topo = empilhar(atual, topo);
        atual = atual->dir; // navega para a direita
    }else if(n == ".." && strcmp(atual, raiz) != 0){
        atual = topo->p;
        topo = desempilhar(topo);
    }else{ // se escolheu caminho inexistente ou opção inválida
        printf("operacao invalida!\n");
        }
    }


int main(){
    char n[50], op[50];
    Nodo *raiz = NULL, *atual = raiz, *p;
    Pilha* topo = NULL;
    Fila* inicio = NULL;
    do{
        printf("->\n");
        scanf("%s", op);

        if(strcmp(op, "ls") == 0){

        }
        else if(strcmp(op, "ma") == 0){
            
        }
        else if(strcmp(op, "mp") == 0){
            scanf("%s", n);
            inserirPasta_Arquivo(atual, n, 'p');
        }
        else if(strcmp(op, "cd") == 0){
            scanf("%s", n);
            navergaEntrePastas(atual, n, topo, raiz);
        }
        else if(strcmp(op, "rm") == 0){
            
        }
        else if(strcmp(op, "ex") == 0){
            
        }
        else{
            printf("comando invalido");
        }
    }while(strcmp(op, "ex") != 0);

    return 0;
}
