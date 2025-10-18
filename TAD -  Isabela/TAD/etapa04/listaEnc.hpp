#include <iostream>
#include <string>
using namespace std;


class No{
public:
    int dado;
    No* prox;
    No* ant;

    No(int valor){
        dado = valor;
        prox = nullptr;
        ant = 0;
    }
};


class Lista {
private:
    No* prim;
    No* fim;
    int qtde;
    
public:
    Lista(){
        prim = nullptr;
        fim = nullptr;
        qtde = 0;
    }

    Lista(const int dados2[], int qtde2) {
        prim = nullptr;
        fim = nullptr;
        qtde = 0;

        for(int i = 0; i < qtde2; i++){
            No* novo = new No(dados2[i]);
            if(prim == nullptr){
                prim = fim = novo;
            } else{
                fim->prox = novo;
                novo->ant = fim;
                fim = novo;
            }
            ++qtde;
        }
        std::cout << "Objeto construído com " <<qtde<<" elementos\n";
    }

    ~Lista(){
        No* atual = prim;
        while (atual != nullptr){
            No* prox = atual->prox;
            delete atual;
            atual = prox;
        }
    }

    void print(){
        No* p = prim;
        std::cout << "[";
        while(p != nullptr){    
            std::cout <<p->dado<< ", ";
            p = p->prox;
        }
        std::cout <<"]";
    }

    bool anexar(int elemento){
        No* novo = new No(elemento);

        if(prim == nullptr){
            prim = fim = novo;
        } else{
            fim->prox = novo;
            novo->ant = fim;
            fim = novo;
        }
        qtde++;
        return true;
    }

    bool inserir(int elemento, int pos){
        if (pos < 0) return false;
        if (pos > qtde) return false;

        No* novo = new No(elemento);

        if(qtde == 0){
            prim = fim = novo;
        } else if (pos == 0){
            novo->prox = prim;
            prim->ant = novo;
            prim = novo;
        } else{
            No* atual = prim;
            for(int i = 0; i < pos; i++){
                atual = atual->prox;
            }
            novo->prox = atual;
            novo->ant = atual->ant;
            atual->ant->prox = novo;
            atual->ant = novo;
        }
        qtde++;
        return true;
    }

    int tamanho(){
        return qtde;
    }

    int removerPorPosicao(int pos){
        if (pos < 0) return -999;
        if (pos >= qtde) return -999;

        No* atual = prim;

        for(int i = 0; i < pos; i++){
            atual = atual->prox;
        }

        int ex = atual->dado;

        if(atual == prim){
            prim = atual->prox;
            if(prim != nullptr){
                prim->ant = nullptr;
            }
        } else if (atual==fim){
            fim = atual->ant;
            if(fim != nullptr){
                fim->prox = nullptr;
            }
        } else{
            atual->ant->prox = atual->prox;
            atual->prox->ant = atual->ant;
        }

        delete atual;
        qtde--;
        return ex;
    }

    int removerPorElemento(int elemento){
        No* atual = prim;
        int pos;
        
        for(int i = 0; i < qtde; i++){
            if(atual->dado == elemento){
                pos = i;
                break;
            }
            atual = atual->prox;
        }

        if(atual == nullptr) return -999;

        if(atual == prim){
            prim = atual->prox;
            if(prim != nullptr){
                prim->ant = nullptr;
            }
        }
        else if (atual == fim){
            fim = atual->ant;
            if(fim != nullptr){
                fim->prox = nullptr;
            }
        }
        else{
            atual->ant->prox = atual->prox;
            atual->prox->ant = atual->ant;
        }

        delete atual;
        qtde--;
        return pos;
    }

    bool substituir (int pos, int elemento){
        if (pos < 0) return false;
        if (pos >= qtde) return false;
    
        No* atual = prim;

        for(int i = 0; i < pos; i++){
            atual = atual->prox;
        }

        atual->dado = elemento;
        return true;
    }

    int getPosicao(int elemento){
        No* atual = prim;
        int pos;

        for(int i = 0; i < qtde; i++){
            if(atual->dado == elemento){
                pos = i;
                return pos;
            }
            atual = atual->prox;
        }

        return -1;
    }

    int getElemento(int pos){
        if (pos < 0) return -999;
        if (pos >= qtde) return -999;
    
        No* atual = prim;

        for(int i = 0; i < pos; i++){
            atual = atual->prox;
        }
        return atual->dado;
    }

    string toString(){
        string str = "[";
        No* atual = prim;

        for (int i=0; i < qtde; i++){
            str.append(to_string(atual->dado));
            if (atual->prox != nullptr) str.append(",");
            atual = atual->prox;
        }
        str.append("]");
        return str;
    }
};