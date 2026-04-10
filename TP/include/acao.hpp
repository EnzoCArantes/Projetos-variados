#ifndef ACAO_H
#define ACAO_H

class Acao{
public:
    static int precos_size;
    static int num_acoes;

    Acao();
    Acao(int ident, int w);
    ~Acao();

    float get_preco(int index) const;
    void set_preco(float valor);

    int get_identificador() const;

    Acao* get_prox_acao() const;
    void set_prox_acao(Acao* prox);

    int get_num_acoes() const;

    int get_size_historico() const;

    void cotacao(float valor);


private:
    int identificador, size_historico;
    float* precos;

    Acao* prox_acao;
};

#endif