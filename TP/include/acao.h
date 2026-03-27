#ifndef ACAO_H
#define ACAO_H

class Acao{
public:
    Acao();
    Acao(int ident, int &w);
    ~Acao();

    int get_preco(int index) const;
    void set_preco(int valor);

    int get_identificador() const;

    Acao* get_prox_acao() const;
    void set_prox_acao(Acao* prox);

    void cotacao(int valor);


private:

    int identificador;
    static int* precos_size;
    int* precos;

    Acao* prox_acao;
};

#endif