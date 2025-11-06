#include <iostream>

using namespace std;

class No {
public:
    int dado;
    No* ant;
    No* prox;

    No() {} // permite criar um nó vazio

    No (int elemento) { // inicializa um nó pronto para entrar na lista
        this->dado = elemento;
        this->ant = nullptr;
        this->prox = nullptr;
    }
};

class Lista {
private: // somente uso interno
    No* prim;
    No* fim;
    int qtde;

    // RETORNA O PONTEIRO PARA O NÓ NA <POS>
    No* getNo (int pos) {
        No* ref;

        // qtde / 2: verifica se a pos está mais próxima do prim ou do fim
        if (pos < this->qtde / 2) { // se estiver mais próxima do prim
            ref = this->prim; // ref = inicia a busca a partir do primeiro nó

            for (int i = 0; i < pos; i++) {
                ref = ref->prox;
            }

        } else { // se estiver mais próxima do fim
            ref = this->fim; // ref = inicia a busca a partir do último nó

            for (int i = this->qtde - 1; i > pos; i--) {
                ref = ref->ant;
            }
        }

        return ref;
    }

    // REFERÊNCIA: DIREITA DO NÓ
    void insereDireita (No* novo, No* ref) {
        novo->ant = ref;
        novo->prox = ref->prox;
        ref->prox->ant = novo;
        ref->prox = novo;
    }

    // REFERÊNCIA: ESQUERDA DO NÓ
    void insereEsquerda (No* novo, No* ref) {
        novo->prox = ref;
        novo->ant = ref->ant;
        ref->ant->prox = novo;
        ref->ant = novo;
    }

////////////////////////////////////////////////////////////////////////////////////////////////////////

public:
    // CONSTRUTOR
    Lista () { // inicializa a lista quando ela é criada
        this->prim = nullptr;
        this->fim = nullptr;
        this->qtde = 0;
    }

    // DESTRUTOR
    ~Lista () {
        No* aux;

        while (this->prim != nullptr) { // enquanto a lista não estiver vazia
            aux = this->prim; // guarda o nó atual em aux
            this->prim = this->prim->prox; // avança o ponteiro primeiro para o próximo nó
            delete aux; // deleta o nó que estava em aux
        }
    }

    // PRINT: IMPRIME A LISTA NO TERMINAL
    void print () {
        cout << "["; // imprime o colchete de abertura
        No* aux = this->prim; // cria um ponteiro aux e faz ele apontar para o prim nó da lista

        while (aux != nullptr) { // percorre enquanto não chegar ao fim da lista
            cout << aux->dado << " "; // imprime o valor armazenado no nó atual
            aux = aux->prox; // faz o ponteiro andar para o próximo nó da lista
        }

        cout << "]" << endl; // imprime o colchete de fechamento e quebra a linha (endl)
    }

    // ANEXAR: INSERE UM NOVO NÓ NO <FINAL> DA LISTA
    bool anexar (int elemento) {
        No* novo = new No(elemento); // cria um novo nó

        if (this->fim == nullptr) { // se a lista está vazia
            this->prim = novo;

        } else {
            this->fim->prox = novo; // último nó é igual ao novo

            // liga o novo nó ao anterior, que antes era o fim
            novo->ant = this->fim; // [10] → [20] → [30] → [40] → [50] (anterior de 50 agora é 40)
        }
        
        this->fim = novo; // atualiza o fim
        this->qtde++; // atualiza a quantidade
        return true;
    }

    // INSERIR: INSERE UM NOVO NÓ EM UMA <POS> DA LISTA
    bool inserir (int elemento, int pos) {
        No* novo = new No(elemento); // cria um novo nó

        // CASO 1: inserção na lista vazia
        if (this->prim == nullptr) {
            this->prim = novo;
            this->fim = novo;
            this->qtde++;    
            
        // CASO 2: inserção no início (pos == 0)
        } else if (pos == 0) {
            novo->prox = this->prim; // o próximo é o antigo primeiro
            novo->ant = nullptr; // novo início não tem anterior
            this->prim->ant = novo; // o antigo primeiro deve apontar para o novo como anterior
            this->prim = novo; // o primeiro se torna o novo
            
        // CASO 3: inserção no fim (pos == qtde)
        } else if (pos == this->qtde) {
            this->anexar(elemento);
            
        // CASO 4: inserção no meio
        } else {
            // No* ref = this->getNo(pos); // o nó de ref fica (pos - 1) do novo nó 
            // this->insereDireita(novo, ref);

            No* ref = this->getNo(pos); // o nó de ref fica exatamente na pos do novo nó
            this->insereEsquerda(novo, ref);
        }     
    
        return true;
    }

    // REMOVER POR POSIÇÃO
    bool removerPorPosicao (int pos) {
        if (pos < 0 || pos >= this->qtde) return false; // posições inválidas
        
        No* remover = this->getNo(pos);

        // CASO 1: remover no início (pos == 0)
        if (pos == 0) {
            this->prim = remover->prox; // atualiza o prim = prox

            if (this->prim != nullptr) { // se houver mais de um nó
                this->prim->ant = nullptr; // atualiza o ant para null
            } else {
                this->fim = nullptr; // atualiza o fim para null
            }
        
        // CASO 2: remover no fim (pos == this->qtde)
        } else if (pos == this->qtde) {
            this->fim = remover->ant; // atualiza o fim = ant
            this->fim->prox = nullptr; // atualiza o fim para null

        // CASO 3: remover no meio
        } else {
            remover->ant->prox = remover->prox;
            remover->prox->ant = remover->ant;
        }
        
        delete remover; // remove o nó
        this->qtde--; // atualiza a qtde
        return true;
    }

    // REMOVER POR ELEMENTO
    bool removerPorElemento (int elemento) {
        No* atual = this->prim; // ponteiro atual usado para percorrer a lista

        while (atual != nullptr) { // percorre a lista enquanto o atual não chegar ao fim
            if (atual->dado == elemento) { // se o dado do nó atual == elemento
                // CASO 1: remover no início (pos == 0)
                if (atual == this->prim) {
                    this->prim = atual->prox; // atualiza o prim = prox

                    if (this->prim != nullptr) { // se houver mais de um nó
                        this->prim->ant = nullptr; // atualiza o ant para null
                    } else {
                        this->fim = nullptr; // atualiza o fim para null
                    }
                
                // CASO 2: remover no fim (pos == this->qtde)
                } else if (atual == this->fim) {
                    this->fim = atual->ant; // atualiza o fim = ant
                    this->fim->prox = nullptr; // atualiza o fim para null

                // CASO 3: remover no meio
                } else {
                    atual->ant->prox = atual->prox;
                    atual->prox->ant = atual->ant;
                }

                delete atual; // remove o nó
                this->qtde--; // atualiza a qtde
                return true;
            }
                       
            // se o nó atual != elemento, então, avança para o prox
            atual = atual->prox;
        }
        
        return false;
    }
    


};