#include <iostream>
#include <string>
using namespace std;

class Lista {
    int* dados;
    int qnt;
    int tam;
    static const int TAMANHO = 10;

    void VerificaAumenta(){
        if(this->qnt < tam)return;

        int novoTam = this->tam * 2;

        int* novo = new int[novoTam];
        for(int i = 0; i < this->qnt; i++){
            novo[i] = dados[i];
        }
        delete[] dados;
        dados = novo;
        tam = novoTam;
    }

    void VerificaDiminui() {
        if((double)this->qnt / this->tam > 0.25) return;

        int novoTam = this->tam / 2;
        int* novo = new int[novoTam];

        for (int i = 0; i < this->qnt; i++){
            novo[i] = dados[i];
        }
        delete[] dados;
        dados = novo;
        this->tam = novoTam;
    }

    public:
        Lista(){
            this->qnt = 0;
            this->tam = TAMANHO;
            this->dados = new int[TAMANHO];
        }

        Lista(int* dados2, int qnt2, int tam2){
            this->qnt = qnt2;
            this->tam = tam2;
            this->dados = new int[tam2];

            for(int i = 0; i < qnt2; i++){
                dados[i] = dados2[i];
            }
        }

        ~Lista() {
            delete[] dados;
        }

        void print(){
            std::cout << "[";
            for(int i = 0; i < this->qnt; i++){
                cout << dados[i];
                if(i < this->qnt - 1) cout << ", ";
            }
            cout << "]";
        }

        bool anexar(int elemento) {
            VerificaAumenta();
            dados[this->qnt] = elemento;
            this->qnt++;
            return true;
        }

        bool inserir(int elemento, int pos){
            if(pos < 0 || pos > this->qnt) return false;

            VerificaAumenta();

            for(int i = this->qnt; i > pos; i--){
                dados[i] = dados[i-1];
            }
            dados[pos] = elemento;
            this->qnt++;
            return true;
        }

        int tamanho(){
            return this->tam;
        }

        int removerPorPosicao(int pos){
            if(pos < 0 || pos >= this->qnt) return 0;

            int elemento = dados[pos];

            for(int i = pos; i < this->qnt - 1; i++){
                dados[i] = dados[i+1];
            }
            VerificaDiminui();
            this->qnt--;
            return elemento;
        }

        bool removerPorPosicao2(int pos, int* endereco){

        }

        bool removerPorElemento(int elemento){
            int pos = -1;
            for(int i = 0; i < this->qnt; i++){
                if(dados[i] == elemento){
                    pos = i;
                    break;
                }
            }

            if(pos == -1) return false;
            this->removerPorPosicao(pos);
            return true;
        }

        bool substituir(int pos, int elemento){
            if(pos < 0 || pos >= this->qnt) return false;

            dados[pos] = elemento;
            return true;
        }

        int getPosicao(int elemento){
            int pos = -1;
            for(int i = 0; i < this->qnt; i++){
                if(dados[i] == elemento){
                    return i;
                }
            }
            return -1;
        }

        int getElemento(int pos){
            if(pos < 0 || pos >= this->qnt) return false;
            return dados[pos];
        }

        string toString(){
            string str = "[";
            for(int i = 0; i < this->qnt; i++){
                str.append(to_string(dados[i]));
                if(i < this->qnt -1) str.append(", ");
            }
            str.append("]");
        }
};