#include <iostream>
#include <string>
using namespace std;

class Lista {
    int* dados;
    int qtde;
    int tam; 
    static const int TAMANHO = 10;

    void verificaAumenta() {
        if (qtde < tam) return;
        
        int novoTamanho = tam * 2;
        int* novo = new int[novoTamanho];
    
        for (int i=0; i < qtde; i++) {
            novo[i] = dados[i];
        }
    
        delete[] dados;
        dados = novo;
        tam = novoTamanho;
    }

    
    void verificaDiminui() {
        
        if ((double)qtde / tam > 0.25) return;
        
        int novoTamanho = tam / 2;

        int* novo = new int[novoTamanho];

        for (int i=0; i < qtde; i++) {
            novo[i] = dados[i];
        }

        delete[] dados;

        dados = novo;
        tam = novoTamanho;
    }


    public:
        Lista(){
            this->dados = new int[TAMANHO];
            this->qtde = 0;
            this->tam = TAMANHO;
            std::cout << "Objeto construido (padrão)" << std::endl;
        }

        Lista(int* dados2, int qtde2, int tam2) {
            this->dados = new int[tam2];
            for(int i = 0; i < qtde2; i++){
                this->dados[i] = dados2[i];
            }
            this->qtde = qtde2;
            this->tam = tam2;
            std::cout << "Objeto construido" << std::endl;
        }

        ~Lista(){
            delete[] this->dados;
            std::cout << "Objeto destruido" << std::endl;
        }
        
        void print(){
            std::cout << "[";
            for (int i=0; i < qtde; i++){    
                cout << dados[i];
                if (i < qtde -1) cout << ",";
            }
            cout << "]" << endl;
        }

        bool anexar(int elemento){
            verificaAumenta();
            dados[qtde] = elemento;
            qtde++;
            return true;
        }

        bool inserir (int elemento, int pos){
            if (pos < 0) return false;
            if (pos > qtde) return false;

            verificaAumenta();

            for (int i = qtde; i > pos; i--){
                dados[i] = dados[i-1];
            }

            dados[pos] = elemento;
            qtde++;
            return true;  
        }

        int tamanho(){
            return qtde;
        }


        int removerPorPosicao1(int pos){
            if (pos < 0) return -999;
            if (pos >= qtde) return -999;
        
            int elementoRemovido = dados[pos];

            for (int i = pos; i < qtde-1; i++) {
                dados[i] = dados[i+1];
            }
            qtde--;
        
            verificaDiminui();

            return elementoRemovido;
        }


        bool removerPorPosicao2 (int pos, int* endereco){
            if (pos < 0) return false;
            if (pos >= qtde) return false;
        
            int elementoRemovido = dados[pos];

            for (int i = pos; i < qtde - 1; i++) {
                dados[i] = dados[i+1];
            }
            qtde--;
        
            verificaDiminui();
        
            *endereco = elementoRemovido;
            return true;
        }


        int removerPorElemento(int elemento){
            int pos = -1;
            for (int i=0; i < qtde; i++) {
                if (elemento == dados[i]) {
                    pos = i;
                    break;
                }
            }
        
            if (pos == -1) return -1;
        
            removerPorPosicao1(pos);
            return pos;
        }


        bool substituir (int pos, int elemento){
            if (pos < 0) return false;
            if (pos >= qtde) return false;
        
            dados[pos] = elemento;
            return true;
        }

        int getPosicao(int elemento){
            for (int i=0; i < qtde; i++) {
                if (elemento == dados[i]) {
                    return i;
                }
            }
            return -1;
        }

        int getElemento(int pos){
            if (pos < 0) return -999;
            if (pos >= qtde) return -999;
        
            return dados[pos];
        }

        string toString(){
            string str = "[";

            for (int i=0; i < qtde; i++){
                str.append(to_string(dados[i]));
                if (i < qtde -1) str.append(",");
            }
            str.append("]");
            return str;
        }
};

int main(){

}