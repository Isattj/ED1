#include <iostream>
using namespace std;

class No{
public:
    int dado;
    No* prox;
    No* ant;

    No(int valor){
        this->dado = valor;
        this->prox = nullptr;
        this->ant = nullptr;
    }
};

class Lista {
    No* prim;
    No* fim;
    int qnt;

    No* getNo(int pos){
        if(pos < 0 || pos >= this->qnt) return nullptr;

        No* ref;
        if(pos < this->qnt / 2){
            ref = this->prim;
            for(int i = 0; i < pos; i++){
                ref = ref->prox;
            }
        } else{
            ref = this->fim;
            for(int i = this->qnt - 1; i > pos; i--){
                ref = ref->ant;
            }
        }

        return ref;
    }

    void inserirDireita(No* novo, No* ref){
        novo->ant = ref;
        novo->prox = ref->prox;
        ref->prox->ant = novo;
        ref->prox = novo;

    }

    void inserirEsquerda(No* novo, No* ref){
        novo->prox = ref;
        novo->ant = ref->ant;
        ref->ant->prox = novo;
        ref->ant = novo;
    }

    public:
        Lista() {
            this->prim = nullptr;
            this->fim = nullptr;
            this->qnt = 0;
        }

        ~Lista(){
            No* aux;

            while(aux != nullptr){
                aux = this->prim;
                this->prim = this->prim->prox;
                delete aux;
            }
        }

        bool Anexar(int elemento){

        }

        bool Inserir(int elemento, int pos){

        }

        bool removerPorPosicao(int pos){

        }

        bool removerPorElemento(int elemento){

        }

};