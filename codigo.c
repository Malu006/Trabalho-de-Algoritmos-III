#include <stdio.h>
#include <stdlib.h>

typedef struct nodo {
    int valor;
    struct nodo *esq;
    struct nodo *dir;
} Nodo;

// Estruturas mantidas para compatibilidade
typedef struct pilha {
    Nodo *p;
    struct pilha* prox;
} Pilha;

typedef struct fila {
    Nodo *p;
    struct fila* prox;
} Fila;

Nodo* criarNodo(int v){
    Nodo *p = (Nodo*)malloc(sizeof(Nodo));
    p->valor = v;
    p->esq = NULL;
    p->dir = NULL;
    return p;
}

Nodo* inserirNodo(int v, Nodo* p){
    Nodo *novo = criarNodo(v);
    if(!p)
        return novo;
    else{
        if(v < p->valor){
            p->esq = inserirNodo(v, p->esq);
        }
        else{
            p->dir = inserirNodo(v, p->dir);
        }
        return p;
    }

}

void mostrarTudo(Nodo* p, int nivel){
    // verifica se o nodo p existe
    if(p){
        int i=0;

        if(p->dir)
            mostrarTudo(p->dir, nivel+1);

        while(i<nivel){
            printf("\t");
            i++;
        }
        printf("%d\n\n",p->valor);

        if(p->esq)
            mostrarTudo(p->esq, nivel+1);
    }else
        printf("\n"); // estrutura vazia
}

Nodo* maiorSubEsq(Nodo *p){
    if(!p)
        return NULL;
    Nodo *aux = p->esq;
    while(aux->dir)
        aux = aux->dir;
    return aux;
}

Nodo* excluirNodo(Nodo *p, int v){
    if(!p){
        return NULL;
    }else if(v < p->valor){
        p->esq = excluirNodo(p->esq, v);
        return p;
    }else if(v > p->valor){
        p->dir = excluirNodo(p->dir, v);
        return p;
    }else{
        Nodo *aux;
        if(!p->esq && !p->dir){
            free(p);
            return NULL;
        }else if(!p->esq){
            aux = p;
            p = p->dir;
            free(aux);
        }else if(!p->dir){
            aux = p;
            p = p->esq;
            free(aux);
        }else{
            Nodo *mse = maiorSubEsq(p);
            p->valor = mse->valor;
            p->esq = excluirNodo(p->esq, mse->valor);
        }
        return p;
    }
}

Nodo* buscarProf(Nodo *p, int v){
    if(!p) 
        return NULL;
    else if(p->valor == v)
        return p;
    else{
        Nodo *aux = buscarProf(p->esq, v); 
        if(aux) 
            return aux;
        return buscarProf(p->dir, v); 
    }
}

int main() {
    int op, v;
    Nodo *raiz = NULL;

    do {
        printf("Opcoes:\n");
        printf("1 - inserir nodo\n");
        printf("2 - excluir nodo\n");
        printf("3 - buscar\n");
        printf("0 - sair\n");
        printf("op: ");
        scanf("%d", &op);

        switch (op) {
            case 1:
                printf("Informe o valor (int): ");
                scanf("%d", &v);
                raiz = inserirNodo(v, raiz);
                printf("\n\n\n\n\n");
                mostrarTudo(raiz, 0);
                break;
            case 2:
                printf("Informe o valor (int): ");
                scanf("%d", &v);
                raiz = excluirNodo(raiz, v);
                printf("\n\n\n\n\n");
                mostrarTudo(raiz, 0);
                break;
            case 3:
                printf("Informe o valor (int): ");
                scanf("%d", &v);
                if (buscarProf(raiz, v)){ 
                    printf("valor encontrado\n");
                }
                else{
                    printf("valor nao pertence a arvore\n");
                }
                printf("\n\n\n\n\n");
                mostrarTudo(raiz, 0);
                break;
            case 0:
                printf("saindo...\n");
                break;
            default:
                printf("opcao invalida\n\n\n\n\n");
                mostrarTudo(raiz, 0);
                break;
        }
    } while (op != 0);

    return 0;
}
