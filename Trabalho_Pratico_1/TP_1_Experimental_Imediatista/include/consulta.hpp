#ifndef CONSULTA_H
#define CONSULTA_H

#include "acao.hpp"

#include <iostream>
#include <cmath>

class Acao;

struct item_consulta
{
    float valor_parical = 0, valor_total = 0;
    Acao *acao = nullptr;
};

float Ri(Acao *acao, int i);

float RET(Acao *acao, int w); // Metricas[0]

float AVGRET(Acao *acao, int w); // Metricas[1]

float STAB(Acao *acao, int w); // Metricas[2]

float CONS(Acao *acao, int w); // Metricas[3]

bool set_valores_parciais(item_consulta *itens, int quant_itens, int w, std::string metrica);

item_consulta *merge_sort_itens(item_consulta *itens, int quant_itens);

item_consulta *insertion_sort_itens(item_consulta *itens, int quant_itens, int metrica);

bool ordenacao_global(item_consulta *itens, int quant_itens, int w, std::string *metricas, int num_metricas, float *pesos);

bool ordenacao_metrica(item_consulta *itens, int quant_itens, int metrica);

#endif