#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct nodo{
    char nome[50];
    char tipo; // pasta (p) ou arquivo (a)
    struct nodo *esq; //filho
    struct nodo *dir; //irmão
} Nodo;

typedef struct pilha{
    Nodo *p;
    struct pilha* prox;
} Pilha;

typedef struct fila{
    Nodo *p;
    struct fila* prox;
} Fila;

void MostrarCaminho(Pilha *topo){ //1.
    if (topo == NULL){
        return; 
    }
        MostrarCaminho(topo->prox);
        printf("-%s", topo->p->nome);
}

void ConteudoPastas(Nodo* atual){ //2.
    Nodo *aux = atual->esq; 

    if(aux == NULL){
        return; 
    }
    while (aux!=NULL){
        if(aux->tipo == 'p'){
            printf("%s-\n", aux->nome); //se for pasta colocar "-"
        }else{
            printf("%s\n", aux->nome); 
        }
        aux=aux->dir; 
        }
    }

void copiarStr(char dest[], char orig[], int ini, int fim){ //função do prof
    int i=0, tam=strlen(orig);
    while(i+ini<tam && i<fim-ini && orig[i+ini] != '\0' && orig[i+ini] != '\n'){
        dest[i] = orig[i+ini];
        i++;
    }
    dest[i] = '\0';
}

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
void criarArquivo(Nodo *atual, char nome[]){
    inserirPasta_Arquivo(atual, nome, 'a');
}

void liberarArvore(Nodo *p){
    if(p == NULL){
        return;
    }

    liberarArvore(p->esq);
    liberarArvore(p->dir);
    free(p);
}

int remover(Nodo *atual, char nome[]){
    Nodo *aux = atual->esq;
    Nodo *ant = NULL;

    while(aux != NULL && strcmp(aux->nome, nome) != 0){
        ant = aux;
        aux = aux->dir;
    }

    if(aux == NULL){
        return 0;
    }

    if(ant == NULL){
        atual->esq = aux->dir;
    }else{
        ant->dir = aux->dir;
    }

    aux->dir = NULL;
    liberarArvore(aux);

    return 1;
}

int main(){
    char str[14], cmd[3], par[11]; //variáveis do prof ( "n" virou "par")

    Nodo *raiz = criarNodo("raiz", 'p'); 
    Nodo *atual = raiz; 
    Pilha *topo = NULL;

    do{
        if (atual == raiz) {
            printf("->"); 
        } else {
            MostrarCaminho(topo);
            printf("-%s->", atual->nome);
        }
    
        fflush(stdin); //prof 
        gets(str);
        if (strlen(str) == 0) continue; 

        copiarStr(cmd, str, 0, 2);
        copiarStr(par, str, 3, 13);

        if(strcmp(cmd, "ls") == 0){
            ConteudoPastas(atual);
        }

        else if(strcmp(cmd, "ma") == 0){
            inserirPasta_Arquivo(atual, par, 'a');
        }

        else if(strcmp(cmd, "mp") == 0){
            inserirPasta_Arquivo(atual, par, 'p');
        }
        else if(strcmp(cmd, "cd") == 0){
            navergaEntrePastas(&atual, par, &topo, raiz);
        }
       else if(strcmp(cmd, "rm") == 0){
    if(remover(atual, par) == 0){
        printf("comando invalido\n");
    }
}
            
        else if(strcmp(cmd, "ex") == 0){
            printf("sistema encerrado\n");
        }
        else{
            printf("comando invalido\n");
        }
    }while(strcmp(cmd, "ex") != 0);

    return 0;
}
