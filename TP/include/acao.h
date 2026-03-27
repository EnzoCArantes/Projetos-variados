#ifndef ACAO_H
#define ACAO_H

class Acao{
public:
    Acao();
    Acao(int ident, int &w);
    ~Acao();

    int get_preco(int index) const;
    void set_preco(int valor);

    void cotacao(int valor);

private:

    int identificador;
    static int* precos_size;
    int* precos;
};

#endif