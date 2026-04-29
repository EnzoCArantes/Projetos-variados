#include "cliente.hpp"
#include <iostream>

Cliente::Cliente()
{
    this->identificador = -1;
    this->num_acoes = -1;
    this->size_vetor_acoes = -1;
    this->acoes = nullptr;
    this->prox_cliente = nullptr;
}

Cliente::Cliente(int ident)
{
    this->identificador = ident;
    this->num_acoes = 0;
    this->size_vetor_acoes = 1;
    this->acoes = new int;
    this->acoes[0] = -1;
    this->prox_cliente = nullptr;
}

Cliente::~Cliente()
{
    delete acoes;
}

int *Cliente::get_acoes() const
{
    return this->acoes;
}

int Cliente::get_num_acoes() const
{
    return this->num_acoes;
}

int Cliente::get_size_vet_acoes() const
{
    return this->size_vetor_acoes;
}

int Cliente::get_identificador() const
{
    return this->identificador;
}

Cliente *Cliente::get_prox_cliente() const
{
    return this->prox_cliente;
}

void Cliente::set_prox_cliente(Cliente *prox)
{
    this->prox_cliente = prox;
}

void Cliente::add_acao(int ident)
{
    if (ident < 0)
    {
        return; // Valor de identificacao invalido
    }
    for (int i = 0; i < (this->size_vetor_acoes); i++)
    {
        if (this->acoes[i] == -1)
        {
            this->acoes[i] = ident;
            this->num_acoes++;
            return;
        }
        else if (i == (this->size_vetor_acoes) - 1)
        { // Nao encontrou nenhum espaco vago dentro do inventario de acoes do usuario
            int *buffer = new int[(this->size_vetor_acoes) + 1];
            for (int z = 0; z < (this->size_vetor_acoes); z++)
            {
                buffer[z] = this->acoes[z];
            }
            buffer[this->size_vetor_acoes] = ident;

            int *new_buffer = this->acoes;

            this->acoes = buffer;
            this->size_vetor_acoes++;
            this->num_acoes++;

            delete[] new_buffer;

            return;
        }
    }
}

void Cliente::rem_acao(int ident)
{
    if (ident < 0)
    {
        return; // Valor de identificacao invalido
    }
    for (int i = 0; i < (this->size_vetor_acoes); i++)
    {
        if (this->acoes[i] == ident)
        {
            this->acoes[i] = -1;
            this->num_acoes--;
            return;
        }
    }
}