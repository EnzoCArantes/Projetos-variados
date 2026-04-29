#include "acao.hpp"
#include <iostream>

Acao::Acao()
{
    this->identificador = -1;
    this->size_historico = -1;
    precos_size = -1;
    this->precos = nullptr;
    this->prox_acao = nullptr;
    for (int i = 0; i < 4; i++)
    {
        this->it_cons_associado[i] = nullptr;
    }
}

Acao::Acao(int ident, int w)
{
    this->identificador = ident;
    this->size_historico = 0;
    this->precos = new float[w]; // Histórico de precos jamais precisa conter mais que w valores
    precos_size = w;             // Tamanho maximo do historico de valores
    for (int i = 0; i < w; i++)
    {
        this->precos[i] = -1;
    }
    this->prox_acao = nullptr;
    for (int i = 0; i < 4; i++)
    {
        this->it_cons_associado[i] = nullptr;
    }
    num_acoes++;
}

Acao::~Acao()
{
    delete this->precos;
}

float Acao::get_preco(int index) const
{
    if (precos_size == -1)
    {
        return -2; // Acao nao foi inicializada corretamente
    }
    if (index < 0 || index >= this->size_historico)
    {
        return -1; // Tentativa de acessar preco fora do historico
    }
    else
    {
        return precos[index];
    }
}

void Acao::set_preco(float valor)
{
    for (int i = 0; i < precos_size; i++)
    {
        if (this->precos[i] == -1)
        {
            this->precos[i] = valor;
            this->size_historico++;
            return;
        }
    }
    // Não encontrou nenhuma posição com valor -1 AKA todas as posições do vetor estão ocupadas
    for (int j = 0; j < (precos_size)-1; j++)
    {
        this->precos[j] = this->precos[j + 1];
    }
    this->precos[(precos_size)-1] = valor;
    //'Arreda' historico, criando espaco para o novo valor e descartando o mais antigo
}

int Acao::get_identificador() const
{
    return this->identificador;
}

Acao *Acao::get_prox_acao() const
{
    return this->prox_acao;
}

void Acao::set_prox_acao(Acao *prox)
{
    this->prox_acao = prox;
}

int Acao::get_num_acoes() const
{
    return num_acoes;
}

int Acao::get_size_historico() const
{
    return this->size_historico;
}

item_consulta *Acao::get_item_consulta(int indice) const
{
    return this->it_cons_associado[indice];
}

void Acao::set_item_consulta(item_consulta *item, int indice)
{
    if (indice >= 4 || indice < 0)
    {
        return;
    }
    this->it_cons_associado[indice] = item;
}

void Acao::cotacao(float valor)
{
    if (valor < 0)
    {
        return; // Tentativa de armazenar um preco invalido
    }
    else
    {
        Acao::set_preco(valor);
    }
}