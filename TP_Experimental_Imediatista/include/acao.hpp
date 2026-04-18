#ifndef ACAO_H
#define ACAO_H

#include "consulta.hpp"

struct item_consulta;

class Acao
{
public:
    static int precos_size;
    static int num_acoes;

    Acao();
    Acao(int ident, int w);
    ~Acao();

    float get_preco(int index) const;
    void set_preco(float valor);

    int get_identificador() const;

    Acao *get_prox_acao() const;
    void set_prox_acao(Acao *prox);

    int get_num_acoes() const;

    int get_size_historico() const;

    item_consulta* get_item_consulta(int indice) const;
    void set_item_consulta(item_consulta* item, int indice);

    void cotacao(float valor);

private:
    int identificador, size_historico;
    float *precos;
    float *metricas;

    item_consulta *it_cons_associado[4];

    Acao *prox_acao;
};

#endif