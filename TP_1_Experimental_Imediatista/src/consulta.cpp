#include "consulta.hpp"

float Ri(Acao *acao, int i)
{
    if (i == 0)
    {
        return 0;
    }
    if (acao->get_preco(i - 1) == 0)
    {
        return 0;
    }
    return ((acao->get_preco(i)) / (acao->get_preco(i - 1))) - 1;
}

float RET(Acao *acao, int w)
{ // Metricas[0]
    if (w == 0)
    {
        return 0;
    }
    if (acao->get_preco(0) == 0)
    {
        return acao->get_preco(w - 1);
    }
    return ((acao->get_preco(w - 1) / acao->get_preco(0)) - 1);
}

float AVGRET(Acao *acao, int w)
{ // Metricas[1]
    if (w == 0)
    {
        return 0;
    }
    if (w == 1)
    {
        return acao->get_preco(0);
    }
    float sum = 0;
    for (int i = 1; i < w; i++)
    {
        sum += Ri(acao, i);
    }
    return sum / (w - 1);
}

float STAB(Acao *acao, int w)
{ // Metricas[2]
    if (w <= 1)
    {
        return 0;
    }
    float sum_r = AVGRET(acao, w);

    float sum_v = 0;

    for (int i = 1; i < w; i++)
    {
        sum_v += pow((Ri(acao, i) - sum_r), 2);
    }

    float VOLw = sqrt(sum_v / (w - 1));

    return 1 / (VOLw + 1);
}

float CONS(Acao *acao, int w)
{ // Metricas[3]
    if (w <= 1)
    {
        return 0;
    }
    float sum_fun_ind = 0;
    for (int i = 1; i < w; i++)
    {
        if (Ri(acao, i) > 0)
        {
            sum_fun_ind++;
        }
    }
    return sum_fun_ind / (w - 1);
}

bool set_valores_parciais(item_consulta *itens, int quant_itens, int w, std::string metrica)
{
    if (metrica == "RET")
    {
        for (int i = 0; i < quant_itens; i++)
        {
            itens[i].valor_parical = RET(itens[i].acao, itens[i].acao->get_size_historico());
        }
        return true;
    }
    else if (metrica == "AVGRET")
    {
        for (int i = 0; i < quant_itens; i++)
        {
            itens[i].valor_parical = AVGRET(itens[i].acao, itens[i].acao->get_size_historico());
        }
        return true;
    }
    else if (metrica == "STAB")
    {
        for (int i = 0; i < quant_itens; i++)
        {
            itens[i].valor_parical = STAB(itens[i].acao, itens[i].acao->get_size_historico());
        }
        return true;
    }
    else if (metrica == "CONS")
    {
        for (int i = 0; i < quant_itens; i++)
        {
            itens[i].valor_parical = CONS(itens[i].acao, itens[i].acao->get_size_historico());
        }
        return true;
    }
    else
    {
        return false; // Valor de metrica incompativel com os predefinidos
    }
}

item_consulta *merge_sort_itens(item_consulta *itens, int quant_itens)
{
    if (quant_itens == 1)
    {
        return itens;
    }

    int quant_arred = (int)ceil((float)quant_itens / 2);

    item_consulta *vetor_esquerdo = merge_sort_itens(itens, quant_itens / 2);
    item_consulta *vetor_direito = merge_sort_itens(itens + quant_itens / 2, quant_arred);

    item_consulta *vetor_ordenado = new item_consulta[quant_itens];

    int ind_e = 0, ind_d = 0, k = 0;
    while (ind_e < quant_itens / 2 && ind_d < quant_arred)
    {
        if (vetor_esquerdo[ind_e].valor_parical > vetor_direito[ind_d].valor_parical)
        {
            vetor_ordenado[k] = vetor_esquerdo[ind_e];
            ind_e++;
            k++;
        }
        else if (vetor_esquerdo[ind_e].valor_parical < vetor_direito[ind_d].valor_parical)
        {
            vetor_ordenado[k] = vetor_direito[ind_d];
            ind_d++;
            k++;
        }
        else if (vetor_esquerdo[ind_e].valor_parical == vetor_direito[ind_d].valor_parical)
        { // Ambos dos itens possuem a mesma pontuacao
            if (vetor_esquerdo[ind_e].acao->get_identificador() < vetor_direito[ind_d].acao->get_identificador())
            {
                vetor_ordenado[k] = vetor_esquerdo[ind_e];
                ind_e++;
                k++;
            }
            else if (vetor_esquerdo[ind_e].acao->get_identificador() > vetor_direito[ind_d].acao->get_identificador())
            {
                vetor_ordenado[k] = vetor_direito[ind_d];
                ind_d++;
                k++;
            }
            else if (vetor_esquerdo[ind_e].acao->get_identificador() == vetor_direito[ind_d].acao->get_identificador())
            {
                // std::cout<<"ELEMENTOS COMPARADOS POSSUEM O MESMO IDENTIFICADOR, DEVERIA SER IMPOSSIVEL"<<std::endl;
                // std::cout<<ind_e<<" "<<vetor_esquerdo[ind_e].acao->get_identificador()<<std::endl;
                // std::cout<<ind_d<<" "<<vetor_direito[ind_d].acao->get_identificador()<<std::endl;
                // std::cout<<quant_itens<<std::endl;
                // exit(-1);
            }
        }
    }
    if (ind_e == quant_itens / 2)
    {
        while (ind_d < quant_arred)
        {
            vetor_ordenado[k] = vetor_direito[ind_d];
            ind_d++;
            k++;
        }
    }
    if (ind_d == quant_arred)
    {
        while (ind_e < quant_itens / 2)
        {
            vetor_ordenado[k] = vetor_esquerdo[ind_e];
            ind_e++;
            k++;
        }
    }

    if (quant_itens == 3)
    {
        delete[] vetor_direito; // Apenas o lado direito do vetor foi criado a partir de um new
    }
    else if (quant_itens > 3)
    {
        delete[] vetor_direito;
        delete[] vetor_esquerdo;
    }

    return vetor_ordenado;
}

item_consulta *insertion_sort_itens(item_consulta *itens, int quant_itens, int metrica)
{
    for (int i = 1; i < quant_itens; i++)
    {
        for (int j = i; j > 0; j--)
        {
            if (itens[j - 1].valor_parical < itens[j].valor_parical)
            {
                item_consulta buffer = itens[j - 1];
                Acao *a_buffer = itens[j - 1].acao;
                itens[j - 1] = itens[j];
                itens[j] = buffer;

                itens[j - 1].acao->set_item_consulta(&itens[j - 1], metrica);
                a_buffer->set_item_consulta(&itens[j], metrica);
            }
            else if (itens[j - 1].valor_parical > itens[j].valor_parical)
            {
                break;
            }
            else
            {
                if (itens[j - 1].acao->get_identificador() > itens[j].acao->get_identificador())
                {
                    item_consulta buffer = itens[j - 1];
                    Acao *a_buffer = itens[j - 1].acao;
                    itens[j - 1] = itens[j];
                    itens[j] = buffer;

                    itens[j - 1].acao->set_item_consulta(&itens[j - 1], metrica);
                    a_buffer->set_item_consulta(&itens[j], metrica);
                }
                else
                {
                    break; // Todos indicies à esquerda já serão menores
                }
            }
        }
    }
    return itens;
}

bool ordenacao_global(item_consulta *itens, int quant_itens, int w, std::string *metricas, int num_metricas, float *pesos)
{
    for (int metr = 0; metr < num_metricas; metr++)
    {
        if (!set_valores_parciais(itens, quant_itens, w, metricas[metr]))
        {
            return false; // Nao foi possivel realizar algum dos itens
        }
        item_consulta *itens_ordenados_parcial = merge_sort_itens(itens, quant_itens);
        for (int i = 0; i < quant_itens; i++)
        {
            itens[i] = itens_ordenados_parcial[i];
        }
        if (quant_itens > 1)
        {
            delete[] itens_ordenados_parcial; // Nao retornou o proprio vetor 'itens', mas sim um vetor criado no HEAP
        }
        for (int i = 0; i < quant_itens; i++)
        {
            itens[i].valor_total += (quant_itens - i) * pesos[metr];
            itens[i].valor_parical = 0;
        }
    }

    for (int i = 0; i < quant_itens; i++)
    {
        itens[i].valor_parical = itens[i].valor_total; // Transfere o valor total para o valor parcial, permitindo o funcionamento do merge sort
    }
    item_consulta *itens_ordenados_total = merge_sort_itens(itens, quant_itens);

    for (int i = 0; i < quant_itens; i++)
    {
        itens[i] = itens_ordenados_total[i];
    }

    if (quant_itens > 1)
    {
        delete[] itens_ordenados_total; // Nao retornou o proprio vetor 'itens', mas sim um vetor criado no HEAP
    }

    return true;
}

bool ordenacao_metrica(item_consulta *itens, int quant_itens, int metrica)
{
    insertion_sort_itens(itens, quant_itens, metrica);
    for (int i = 0; i < quant_itens; i++)
    {
        itens[i].valor_total = quant_itens - i;
    }
    return true;
}