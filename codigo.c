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

void inserirPasta_Arquivo(Nodo *atual, char n[], char tipo) {
    Nodo *novo = criarNodo(n, tipo);
    if(!atual){
        return;
    }
    if(!atual->esq || strcmp(n, atual->esq->nome) < 0) {
        novo->dir = atual->esq; 
        atual->esq = novo;     
    } 
    else{
        Nodo *p_atual = atual->esq;
        while(p_atual->dir != NULL && strcmp(p_atual->dir->nome, n) < 0) {
            p_atual = p_atual->dir;
        }
        novo->dir = p_atual->dir;
        p_atual->dir = novo;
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

void navergaEntrePastas(Nodo **atual, char n[], Pilha **topo, Nodo *raiz) {
    //Voltar para a pasta anterior
    if(strcmp(n, "..") == 0){
        if (*atual != raiz && *topo != NULL) {
            *atual = (*topo)->p;        
            *topo = desempilhar(*topo);
        }
        return;
    }
    //Entrar em uma subpasta
    Nodo *aux = (*atual)->esq;
    while (aux != NULL) {
        if (strcmp(aux->nome, n) == 0 && aux->tipo == 'p') {
            *topo = empilhar(*atual, *topo); 
            *atual = aux;                  
            printf("Entrou em: %s\n", n);
            return;
        }
        aux = aux->dir;
    }

    printf("comando invalido");
}

int main(){
    char n[50], op[50];
    Nodo *raiz = criarNodo("raiz", 'p'); 
    Nodo *atual = raiz; 
    Pilha *topo = NULL;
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
            navergaEntrePastas(&atual, n, &topo, raiz);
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
