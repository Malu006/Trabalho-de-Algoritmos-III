#include<stdio.h>
#include<stdlib.h>

typedef struct nodo{
    int valor;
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

Nodo* criarNodo(int v){
    Nodo *p = (Nodo*)malloc(sizeof(Nodo));
    p->valor = v;
    p->esq = NULL;
    p->dir = NULL;
    return p;
}

void mostrarAtual(Nodo *p){
    // verifica se o nodo p existe
    if(p){
        // verifica filho da direita
        if(p->dir)
            printf("\t%d\n",p->dir->valor);
        else
            printf("\t#\n");

        // mostra atuaal
        printf("%d\n",p->valor);

        // verifica filho da esquerda
        if(p->esq)
            printf("\t%d\n",p->esq->valor);
        else
            printf("\t#\n");
    }else
        printf("#\n"); // estrutura vazia
}

void mostrarTudo(Nodo* p, int nivel){
    if(p){
        int i=0;

        if(p->dir)
            mostrarTudo(p->dir, nivel+1);

        while(i<nivel){
            printf("\t");
            i++;
        }
        printf("%d\n",p->valor);

        if(p->esq)
            mostrarTudo(p->esq, nivel+1);
    }else
        printf("#\n"); // estrutura vazia
}


Nodo* excluirNodo(Nodo *p){
    if(p->esq)
        p->esq = excluirNodo(p->esq);
    if(p->dir)
        p->dir = excluirNodo(p->dir);
    free(p);
    return NULL;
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

Fila* enfileirar(Nodo* no, Fila* inicio){
    Fila* aux = (Fila*)malloc(sizeof(Fila));
    aux->p = no;
    aux->prox = NULL;
    if(!inicio)
        inicio = aux;
    else{
        Fila* x = inicio;
        while(x->prox)
            x = x->prox;
        x->prox = aux;
    }
    return inicio;
}

Fila* desenfileirar(Fila* inicio){
    if(inicio){
        Fila *aux = inicio;
        inicio = inicio->prox;
        free(aux);
        return inicio;
    }else
        return NULL;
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

Nodo* buscarLarg(Fila* inicio, int v){
    if(!inicio)
        return NULL;
    else if(inicio->p->valor == v){
        Nodo* aux = inicio->p; 
        while(inicio) 
            inicio = desenfileirar(inicio);
        return aux;
    }else{ 
        if(inicio->p->esq) 
            inicio = enfileirar(inicio->p->esq, inicio); 
        if(inicio->p->dir) 
            inicio = enfileirar(inicio->p->dir, inicio); 
        inicio = desenfileirar(inicio); 
        return buscarLarg(inicio,v); 
    }
}

int main(){
    int op, v;
    Nodo *raiz = NULL, *atual = NULL, *p;
    Pilha* topo = NULL;
    Fila* inicio = NULL;
    do{
        printf("1 - mostrar nodo atual\n");
        printf("2 - criar novo nodo\n");
        printf("3 - navegar\n");
        printf("4 - excluir nodo\n");
        printf("5 - mostrar arvore inteira\n");
        printf("6 - buscar\n");
        printf("0 - sair\n");
        printf("opcao: ");
        scanf("%d", &op);

        switch(op){
            case 1:
                //printf("mostrar nodo atual\n\n");
                mostrarAtual(atual);
                break;
            case 2:
                //printf("criar novo nodo\n\n");
                printf("Informe o valor (int): ");
                scanf("%d", &v);

                p = criarNodo(v);
                if(atual){ 
                    printf("Escolha:\n");
                    printf("1 - esquerda\n");
                    printf("2 - direita\n");
                    printf("opcao: ");
                    scanf("%d",&op);

                    if(op == 1 && atual->esq == NULL) 
                        atual->esq = p; 
                    else if(op == 2 && atual->dir == NULL)
                        atual->dir = p; 
                    else{ 
                        printf("operacao invalida!\n");
                        free(p);
                        op=99; 
                    }
                }else{
                    raiz = p;
                    atual = p;
                }
                break;
            case 3:
                //printf("navegar\n\n");
                if(!atual) // se estrutura � vazia
                    printf("operacao invalida!\n");
                else{
                    printf("Escolha:\n");
                    printf("1 - esquerda\n");
                    printf("2 - direita\n");
                    printf("3 - raiz\n");
                    printf("4 - subir nivel\n");
                    printf("opcao: ");
                    scanf("%d",&op);

                    if(op == 1 && atual->esq){ // verifica se existe filho da esquerda
                        topo = empilhar(atual, topo);
                        atual = atual->esq; // navega para a esquerda
                    }else if(op == 2 && atual->dir){ // verifica se existe filho da direita
                        topo = empilhar(atual, topo);
                        atual = atual->dir; // navega para a direita
                    }else if(op == 3){
                        while(topo)
                            topo = desempilhar(topo);
                        atual = raiz; // navega para a raiz
                    }else if(op == 4 && atual != raiz){
                        atual = topo->p;
                        topo = desempilhar(topo);
                    }else{ 
                        printf("operacao invalida!\n");
                        op=99;
                    }
                }
                break;
            case 4:
                //printf("excluir nodo\n");
                printf("Escolha:\n");
                printf("1 - esquerda\n");
                printf("2 - direita\n");
                if(atual == raiz)
                    printf("3 - raiz\n");
                printf("opcao: ");
                scanf("%d",&op);

                if(op==1 && atual->esq)
                    atual->esq = excluirNodo(atual->esq);
                else if(op==2 && atual->dir)
                    atual->dir = excluirNodo(atual->dir);
                else if(op==3 && atual == raiz){
                    atual = excluirNodo(atual);
                    raiz = atual;
                }else
                    printf("operacao invalida!\n");
                op=99;
                break;
            case 5:

                mostrarTudo(raiz, 0);
                break;
            case 6:
                printf("Escolha:\n");
                printf("1 - profundidade\n");
                printf("2 - largura\n");
                printf("opcao: ");
                scanf("%d",&op);
                printf("Informe o valor (int): ");
                scanf("%d", &v);

                if(!raiz)
                    printf("operacao invalida!\n");
                else if(op == 1){
                    p = buscarProf(raiz, v); // sempre inicia a busca pela raiz
                    if(p)
                        printf("Valor %d encontrado no endereco %p\n",p->valor, p);
                    else
                        printf("Valor %d nao foi encontrado", v);
                }else if(op == 2){
                    inicio = NULL; // garantir que a fila esteja vazia
                    inicio = enfileirar(raiz,inicio); // enfileirar raiz
                    p = buscarLarg(inicio, v); // executa busca na fila

                    if(p)
                        printf("Valor %d encontrado no endereco %p\n",p->valor, p);
                    else
                        printf("Valor %d nao foi encontrado", v);

                }else
                    printf("operacao invalida!\n");
                op=99;
                break;
            case 0:
                printf("saindo...\n");
                break;
            default:
                printf("operacao invalida!\n");
        }
        printf("\n\n----------------------------------------------------------\n\n");
    }while(op);

    return 0;
}
