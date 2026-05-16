#include "grafo.hpp"

void limpar_lista(Raiz_no *raiz_head)
{
    while (raiz_head != nullptr)
    {
        No_encadeado *buffer = raiz_head->cabeca;
        while (buffer != nullptr)
        {
            No_encadeado *novo_buffer = buffer;
            buffer = buffer->prox;
            delete novo_buffer;
        }

        Raiz_no *raiz_buffer = raiz_head->prox;
        delete raiz_head;
        raiz_head = raiz_buffer;
    }
}

Grafo::Grafo() : dicionario(nullptr), representacao('!'), matriz_adjacencia(nullptr), tamanho_matriz(-1), ocupacao_matriz(-1), lista_adjacencia_head(nullptr), lista_adjacencia_usuario_end(nullptr), lista_adjacencia_tail(nullptr), num_usuarios(-1), num_temas(-1) {}
Grafo::Grafo(char representacao, Dicionario *dicionario) : representacao(representacao), dicionario(dicionario)
{
    this->tamanho_matriz = 1;
    this->ocupacao_matriz = 0;

    this->matriz_adjacencia = nullptr;

    this->lista_adjacencia_head = nullptr;
    this->lista_adjacencia_usuario_end = nullptr;
    this->lista_adjacencia_tail = nullptr;

    this->num_usuarios = 0;
    this->num_temas = 0;
}
Grafo::~Grafo()
{
    if (this->representacao == 'M')
    {
        for (int i = 0; i < this->tamanho_matriz; i++)
        {
            delete[] matriz_adjacencia[i];
        }
        delete[] matriz_adjacencia;
    }
    else
    {
        limpar_lista(this->lista_adjacencia_head);
    }
}

void Grafo::mudar_representacao(char nova_representacao)
{
    if (nova_representacao == this->representacao)
    {
        std::cout << "NOVA REPRESENTACAO IDENTICA A ANTERIOR: " << nova_representacao << " | " << this->representacao << " - mudar_representacao" << std::endl;
        return;
    }
    if (nova_representacao == 'M')
    {
        int num_entidades = num_usuarios + num_temas;
        matriz_adjacencia = new No_matriz*[num_entidades];
        for(int i=0; i<num_entidades; i++){
            matriz_adjacencia[i] = new No_matriz[num_entidades];
        }
        for(int i=0; i<num_entidades; i++){
            for(int z=0; z<num_entidades; z++){
                if(i < num_usuarios){
                    matriz_adjacencia[i][z].espec_linha = 'U';
                    matriz_adjacencia[i][z].identificador_linha = i;
                    dicionario->set_indice_usuario(i, i);
                    dicionario->set_no_usuario(i, nullptr);
                    if(z < num_usuarios){
                        matriz_adjacencia[i][z].espec_coluna = 'U';
                        matriz_adjacencia[i][z].identificador_coluna = z;
                    }
                    else{
                        matriz_adjacencia[i][z].espec_coluna = 'T';
                        matriz_adjacencia[i][z].identificador_coluna = z - num_usuarios;
                    }
                }
                else{
                    matriz_adjacencia[i][z].espec_linha = 'T';
                    matriz_adjacencia[i][z].identificador_linha = i - num_usuarios;
                    dicionario->set_indice_tema(i - num_usuarios, i);
                    dicionario->set_no_tema(i - num_usuarios, nullptr);
                    if(z < num_usuarios){
                        matriz_adjacencia[i][z].espec_coluna = 'U';
                        matriz_adjacencia[i][z].identificador_coluna = z;
                    }
                    else{
                        matriz_adjacencia[i][z].espec_coluna = 'T';
                        matriz_adjacencia[i][z].identificador_coluna = z - num_usuarios;
                    }
                }
            }
        }
        
        ocupacao_matriz = num_entidades;
        if(num_entidades == 0){
            tamanho_matriz = 1;
        }
        else{
            tamanho_matriz = num_entidades;
        }

        //PONTEIROS E INDICES DO DICIONARIO CORRIGIDOS
        //IDENTIFICADORES DA MATRIZ CORRIGIDOS

        while(lista_adjacencia_head != nullptr){
            int indice_linha = lista_adjacencia_head->identificador;
            if(lista_adjacencia_head->especializacao == 'T'){
                indice_linha += num_usuarios;
            }
            while(lista_adjacencia_head->cabeca != nullptr){
                No_encadeado* no_atual = lista_adjacencia_head->cabeca;
                int indice_coluna = no_atual->identificador;
                if(no_atual->especializacao == 'T'){
                    indice_coluna += num_usuarios;
                }
                matriz_adjacencia[indice_linha][indice_coluna].relacao = true;

                lista_adjacencia_head->cabeca = no_atual->prox;
                delete no_atual;
            }
            Raiz_no* buffer = lista_adjacencia_head;
            lista_adjacencia_head = buffer->prox;
            delete buffer;
        }
        lista_adjacencia_tail = nullptr;
        lista_adjacencia_usuario_end = nullptr;
        representacao = nova_representacao;
    }
    else if (nova_representacao == 'L')
    {
        Raiz_no* iterador_raiz = nullptr;

        No_encadeado* iterador_lista;

        bool raiz_iniciada = false;
        bool head_iniciada = false;

        for(int i=0; i<num_usuarios; i++){
            head_iniciada = false;
            if(!raiz_iniciada){
                iterador_raiz = new Raiz_no;
                iterador_raiz->especializacao = 'U';
                iterador_raiz->identificador = i;
                lista_adjacencia_head = iterador_raiz;
                raiz_iniciada = true;
            }
            else{
                iterador_raiz->prox = new Raiz_no;
                iterador_raiz = iterador_raiz->prox;
                iterador_raiz->especializacao = 'U';
                iterador_raiz->identificador = i;
            }
            int indice_usuario = dicionario->get_indice_usuario(i);
            for(int z=0; z<ocupacao_matriz; z++){
                if(matriz_adjacencia[indice_usuario][z].relacao){
                    if(!head_iniciada){
                        iterador_lista = new No_encadeado;
                        iterador_lista->especializacao = matriz_adjacencia[indice_usuario][z].espec_coluna;
                        iterador_lista->identificador = matriz_adjacencia[indice_usuario][z].identificador_coluna;
                        iterador_raiz->cabeca = iterador_lista;
                        head_iniciada = true;
                    }
                    else{
                        iterador_lista->prox = new No_encadeado;
                        iterador_lista->prox->prev = iterador_lista;
                        iterador_lista = iterador_lista->prox;
                        iterador_lista->especializacao = matriz_adjacencia[indice_usuario][z].espec_coluna;
                        iterador_lista->identificador = matriz_adjacencia[indice_usuario][z].identificador_coluna;
                    }
                }
            }
            dicionario->set_no_usuario(i, iterador_raiz);
            dicionario->set_indice_usuario(i, -1);
        }
        lista_adjacencia_usuario_end = iterador_raiz;
        for(int i=0; i<num_temas; i++){
            head_iniciada = false;
            if(!raiz_iniciada){
                iterador_raiz = new Raiz_no;
                iterador_raiz->especializacao = 'T';
                iterador_raiz->identificador = i;
                lista_adjacencia_head = iterador_raiz;
                raiz_iniciada = true;
            }
            else{
                iterador_raiz->prox = new Raiz_no;
                iterador_raiz = iterador_raiz->prox;
                iterador_raiz->especializacao = 'T';
                iterador_raiz->identificador = i;
            }
            int indice_tema = dicionario->get_indice_tema(i);
            for(int z=0; z<ocupacao_matriz; z++){
                if(matriz_adjacencia[indice_tema][z].relacao){
                    if(!head_iniciada){
                        iterador_lista = new No_encadeado;
                        iterador_lista->especializacao = matriz_adjacencia[indice_tema][z].espec_coluna;
                        iterador_lista->identificador = matriz_adjacencia[indice_tema][z].identificador_coluna;
                        iterador_raiz->cabeca = iterador_lista;
                        head_iniciada = true;
                    }
                    else{
                        iterador_lista->prox = new No_encadeado;
                        iterador_lista->prox->prev = iterador_lista;
                        iterador_lista = iterador_lista->prox;
                        iterador_lista->especializacao = matriz_adjacencia[indice_tema][z].espec_coluna;
                        iterador_lista->identificador = matriz_adjacencia[indice_tema][z].identificador_coluna;
                    }
                }
            }
            dicionario->set_no_tema(i, iterador_raiz);
            dicionario->set_indice_tema(i, -1);
        }
        if(ocupacao_matriz > 0){
            for(int i=0; i<tamanho_matriz; i++){
                delete[] matriz_adjacencia[i];
            }
            delete matriz_adjacencia;
            matriz_adjacencia = nullptr;
            ocupacao_matriz = 0;
            tamanho_matriz = 0;
        }
        lista_adjacencia_tail = iterador_raiz;
        representacao = nova_representacao;
    }
    else
    {
        std::cout << "ERRO: ENTRADA INVALIDA: " << nova_representacao << " - mudar_representacao" << std::endl;
    }
}

tupla_retorno* Grafo::add_entidade(int identificador, char especializacao)
{
    if (identificador < 0)
    {
        std::cout << "INDICE PASSADO INVALIDO (INDICE < 0) - add_entidade" << std::endl;
        return nullptr;
    }
    if (especializacao != 'U' && especializacao != 'T')
    {
        std::cout << "ERRO: ENTRADA INVALIDA: " << especializacao << " NAO ACEITO COMO PARAMETRO DE FUNCAO - add_entidade" << std::endl;
        return nullptr;
    }
    if (representacao == 'M')
    {
        if (ocupacao_matriz == 0)
        {
            matriz_adjacencia = new No_matriz *;
            matriz_adjacencia[0] = new No_matriz;
            matriz_adjacencia[0][0].identificador_linha = identificador;
            matriz_adjacencia[0][0].espec_linha = especializacao;
            matriz_adjacencia[0][0].identificador_coluna = identificador;
            matriz_adjacencia[0][0].espec_coluna = especializacao;
            ocupacao_matriz++;
            if(especializacao == 'U'){
                num_usuarios++;
            }
            else{
                num_temas++;
            }

            tupla_retorno* retorno = new tupla_retorno;
            retorno->indice_matriz = 0;
            retorno->raiz_no = nullptr;
            return retorno;
        }
        else
        {
            if (ocupacao_matriz == tamanho_matriz)
            {
                No_matriz **buffer = new No_matriz *[tamanho_matriz * 2];
                for (int i = 0; i < tamanho_matriz * 2; i++)
                {
                    buffer[i] = new No_matriz[tamanho_matriz * 2];
                    if(i < tamanho_matriz){
                        for(int z=0; z<tamanho_matriz; z++){
                            buffer[i][z] = matriz_adjacencia[i][z];
                        }
                        delete[] matriz_adjacencia[i];
                    }
                }
                delete[] matriz_adjacencia;
                matriz_adjacencia = buffer;
                tamanho_matriz *= 2;
            } // REDIMENSAO FEITA, CASO NECESSARIO
        }

        
        for(int i=0; i<ocupacao_matriz; i++){ //DEFINICAO DE VALORES PARA NOVA COLUNA
            matriz_adjacencia[i][ocupacao_matriz].identificador_linha = matriz_adjacencia[i][0].identificador_linha;
            matriz_adjacencia[i][ocupacao_matriz].identificador_coluna = identificador;
            matriz_adjacencia[i][ocupacao_matriz].espec_linha = matriz_adjacencia[i][0].espec_linha;
            matriz_adjacencia[i][ocupacao_matriz].espec_coluna = especializacao;
        }
        for(int i=0; i<ocupacao_matriz; i++){ //DEFINICAO DE VALORES PARA NOVA LINHA
            matriz_adjacencia[ocupacao_matriz][i].identificador_linha = identificador;
            matriz_adjacencia[ocupacao_matriz][i].identificador_coluna = matriz_adjacencia[0][i].identificador_coluna;
            matriz_adjacencia[ocupacao_matriz][i].espec_linha = especializacao;
            matriz_adjacencia[ocupacao_matriz][i].espec_coluna = matriz_adjacencia[0][i].espec_coluna;
        }
        matriz_adjacencia[ocupacao_matriz][ocupacao_matriz].identificador_linha = identificador;
        matriz_adjacencia[ocupacao_matriz][ocupacao_matriz].identificador_coluna = identificador;
        matriz_adjacencia[ocupacao_matriz][ocupacao_matriz].espec_coluna = especializacao;
        matriz_adjacencia[ocupacao_matriz][ocupacao_matriz].espec_linha =  especializacao;

        if(especializacao == 'U'){
            num_usuarios++;
        }
        else{
            num_temas++;
        }

        ocupacao_matriz++;

        tupla_retorno* retorno = new tupla_retorno;
        retorno->indice_matriz = ocupacao_matriz-1;
        retorno->raiz_no = nullptr;
        return retorno;
    }
    else
    {
        Raiz_no *nova_raiz = new Raiz_no;
        nova_raiz->identificador = identificador;
        nova_raiz->especializacao = especializacao;
        if(lista_adjacencia_head == nullptr){
            lista_adjacencia_head = nova_raiz;
            lista_adjacencia_tail = nova_raiz;
            if(especializacao == 'U'){
                num_usuarios++;
                lista_adjacencia_usuario_end = nova_raiz;
            }
            else{
                num_temas++;
            }
            tupla_retorno* retorno = new tupla_retorno;
            retorno->indice_matriz = -1;
            retorno->raiz_no = nova_raiz;
            return retorno;
        }
        else
        {
            if (especializacao == 'U')
            {
                if(lista_adjacencia_usuario_end == nullptr){
                    num_usuarios++;
                    lista_adjacencia_usuario_end = nova_raiz;
                    nova_raiz->prox = lista_adjacencia_head;
                    lista_adjacencia_head = nova_raiz;
                    tupla_retorno* retorno = new tupla_retorno;
                    retorno->indice_matriz = -1;
                    retorno->raiz_no = nova_raiz;
                    return retorno;
                }
                else{
                    num_usuarios++;
                    nova_raiz->prox = lista_adjacencia_usuario_end->prox;
                    lista_adjacencia_usuario_end->prox = nova_raiz;
                    lista_adjacencia_usuario_end = nova_raiz;
                }
            }
            else
            {
                num_temas++;
                lista_adjacencia_tail->prox = nova_raiz;
                lista_adjacencia_tail = nova_raiz;
            }
    
            tupla_retorno* retorno = new tupla_retorno;
            retorno->indice_matriz = -1;
            retorno->raiz_no = nova_raiz;
            
            return retorno;
        }
    }
}

void Grafo::set_relacao(int ident_1, char espec_1, int ident_2, char espec_2, bool relacao)
{
    if (espec_1 == 'U')
    {
        if (ident_1 >= num_usuarios)
        {
            std::cout << "ERRO: ENTRADA INVALIDA: " << ident_1 << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO GRAFO (" << num_usuarios << ") - set_relacao" << std::endl;
            return;
        }
    }
    else if (espec_1 == 'T')
    {
        if (ident_1 >= num_temas)
        {
            std::cout << "ERRO: ENTRADA INVALIDA: " << ident_1 << " MAIOR/IGUAL AO NUMERO DE TEMAS NO GRAFO (" << num_temas << ") - set_relacao" << std::endl;
            return;
        }
    }
    else
    {
        std::cout << "ERRO: ENTRADA INVALIDA: VALOR espec_1 INVALIDO: " << espec_1 << " - set_relacao" << std::endl;
        return;
    }

    if (espec_2 == 'U')
    {
        if (ident_2 >= num_usuarios)
        {
            std::cout << "ERRO: ENTRADA INVALIDA: " << ident_2 << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO GRAFO (" << num_usuarios << ") - set_relacao" << std::endl;
            return;
        }
    }
    else if (espec_2 == 'T')
    {
        if (ident_2 >= num_temas)
        {
            std::cout << "ERRO: ENTRADA INVALIDA: " << ident_2 << " MAIOR/IGUAL AO NUMERO DE TEMAS NO GRAFO (" << num_temas << ") - set_relacao" << std::endl;
            return;
        }
    }
    else
    {
        std::cout << "ERRO: ENTRADA INVALIDA: VALOR espec_2 INVALIDO: " << espec_2 << " - set_relacao" << std::endl;
        return;
    }

    /*
    =====================================
      TRATAMENTO DAS ENTRADAS COMPLETO
    =====================================
    */

    if (this->representacao == 'M')
    {
        if (espec_1 == 'U')
        {
            ident_1 = dicionario->get_indice_usuario(ident_1);
        }
        else
        {
            ident_1 = dicionario->get_indice_tema(ident_1);
        }
        if (espec_2 == 'U')
        {
            ident_2 = dicionario->get_indice_usuario(ident_2);
        }
        else
        {
            ident_2 = dicionario->get_indice_tema(ident_2);
        }

        if (this->matriz_adjacencia[ident_1][ident_2].relacao == relacao)
        {
            std::cout << "AVISO: RELACAO ENTRE " << ident_1 << " E " << ident_2 << " JA ERA IGUAL A " << relacao << " - set_relacao" << std::endl;
            return;
        }
        this->matriz_adjacencia[ident_1][ident_2].relacao = relacao;
        return;
    }
    else
    {
        Raiz_no *raiz;
        if (espec_1 == 'U')
        {
            raiz = this->dicionario->get_no_usuario(ident_1);
        }
        else
        {
            raiz = this->dicionario->get_no_tema(ident_1);
        }

        if (raiz == nullptr)
        {
            std::cout << "ERRO: ENTIDADE COM INDICE " << ident_1 << " NAO ESTA RELACIONADO A UM NO - set_relacao" << std::endl;
            return;
        }
        No_encadeado *iterador = raiz->cabeca;
        if (iterador == nullptr)
        {
            if (!relacao)
            { // Entidade esta na lista de raiz, mas nao possui nenhuma entidade em sua lista && Relacao seria setada como falsa
                std::cout << "AVISO: RELACAO ENTRE " << ident_1 << " E " << ident_2 << " JA ERA IGUAL A " << relacao << " - set_relacao" << std::endl;
                return;
            } // Primeiro elemento na lista da entidade
            raiz->cabeca = new No_encadeado;
            raiz->cabeca->identificador = ident_2;
            raiz->cabeca->especializacao = espec_2;
            return;
        }
        while (iterador->prox != nullptr)
        {
            if (iterador->identificador == ident_2)
            {
                if (relacao)
                {
                    std::cout << "AVISO: RELACAO ENTRE " << ident_1 << " E " << ident_2 << " JA ERA IGUAL A " << relacao << " - set_relacao" << std::endl;
                    return;
                }
                if (iterador->prev != nullptr)
                {
                    iterador->prev->prox = iterador->prox;
                }
                else
                {
                    raiz->cabeca=iterador->prox;//ESTOU REMOVENDO PRIMEIRO ELEMENTO DA LISTA DE MAIS DE 1 ELEMENTO
                }
                iterador->prox->prev = iterador->prev;
                delete iterador;
                return;
            }
            else
            {
                iterador = iterador->prox;
            }
        }
        if (iterador->identificador == ident_2)
        {
            if (relacao)
            {
                std::cout << "AVISO: RELACAO ENTRE " << ident_1 << " E " << ident_2 << " JA ERA IGUAL A " << relacao << " - set_relacao" << std::endl;
                return;
            }
            if (iterador->prev != nullptr)
            {
                iterador->prev->prox = nullptr;
            }
            else
            {
                raiz->cabeca = nullptr; //ESTOU REMOVENDO O PRIMEIRO ELEMENTO DA LISTA DE 1 ELEMENTO
            }
            delete iterador;
            return;
        }
        else
        { // Elemento nao encontrado na lista da entidade
            if (!relacao)
            {
                std::cout << "AVISO: RELACAO ENTRE " << ident_1 << " E " << ident_2 << " JA ERA IGUAL A " << relacao << " - set_relacao" << std::endl;
                return;
            }
            iterador->prox = new No_encadeado;
            iterador->prox->prev = iterador;
            iterador = iterador->prox;
            iterador->identificador = ident_2;
            iterador->especializacao = espec_2;
        }
    }
}

int *Grafo::IDs_seguidores_de(int identificador) const
{
    if (identificador >= num_usuarios)
    {
        std::cout << "ERRO: ENTRADA INVALIDA: " << identificador << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO GRAFO (" << num_usuarios << ") - IDs_seguidores_de" << std::endl;
        return nullptr;
    }
    if (this->representacao == 'M')
    {
        identificador = dicionario->get_indice_usuario(identificador);
        if(identificador < 0){
            std::cout<<"ERRO: NAO FOI POSSIVEL IDENTIFICAR O INDICE DO USUARIO ("<<identificador<<") - IDs_seguidores_de"<<std::endl;
            return nullptr;
        }
        int num_IDs = 0;
        No_inteiro *iterador = new No_inteiro;
        iterador->valor = -1;
        // Inicialmente representa o fim da lista, marcado pelo valor -1.
        for (int i = 0; i < this->ocupacao_matriz; i++)
        {
            if (this->matriz_adjacencia[i][identificador].relacao)
            {
                No_inteiro *buffer = new No_inteiro;
                buffer->prox = iterador;
                iterador = buffer;
                iterador->valor = matriz_adjacencia[i][identificador].identificador_linha;
                num_IDs++;
            }
            int *retorno = new int[num_IDs + 1];
            for (int i = 0; i <= num_IDs; i++)
            {
                retorno[i] = iterador->valor;
                No_inteiro *buffer = iterador;
                iterador = iterador->prox;
                delete buffer;
            }
            return retorno;
        }
    }
    else
    {
        int num_IDs = 0;
        No_inteiro *iterador = new No_inteiro;
        iterador->valor = -1;
        // Inicialmente representa o fim da lista, marcado pelo valor -1.
        Raiz_no *iterador_raiz = this->dicionario->get_no_usuario(0);
        if (iterador_raiz == nullptr)
        {
            std::cout << "AVISO: NENHUM USUARIO FOI INSERIDO NO SISTEMA, NAO E POSSIVEL IDENTIFICAR IDS SEGUIDORES DE " << identificador << " - IDs_seguidores_de" << std::endl;
            int *retorno = new int;
            retorno[0] = -1;
            return retorno;
        }
        while (iterador_raiz != nullptr)
        {
            No_encadeado *iterador_entidades = iterador_raiz->cabeca;
            while (iterador_entidades != nullptr)
            {
                if (iterador_entidades->identificador == identificador)
                {
                    No_inteiro *buffer = new No_inteiro;
                    buffer->prox = iterador;
                    iterador = buffer;
                    iterador->valor = iterador_raiz->identificador;

                    num_IDs++;
                    break;
                }
                iterador_entidades = iterador_entidades->prox;
            }
            iterador_raiz = iterador_raiz->prox;
        }
        int *retorno = new int[num_IDs + 1];
        for (int i = 0; i <= num_IDs; i++)
        {
            retorno[i] = iterador->valor;
            No_inteiro *buffer = iterador;
            iterador = iterador->prox;
            delete buffer;
        }
        return retorno;
    }
}

int *Grafo::IDs_seguidos_por(int identificador) const
{
    if (identificador >= num_usuarios)
    {
        std::cout << "ERRO: ENTRADA INVALIDA: " << identificador << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO GRAFO (" << num_usuarios << ") - IDs_seguidos_por" << std::endl;
        return nullptr;
    }
    if (this->representacao == 'M')
    {
        identificador = dicionario->get_indice_usuario(identificador);
        if(identificador < 0){
            std::cout<<"ERRO: NAO FOI POSSIVEL IDENTIFICAR O INDICE DO USUARIO ("<<identificador<<") - IDs_seguidos_por"<<std::endl;
            return nullptr;
        }
        int num_IDs = 0;
        No_inteiro *iterador = new No_inteiro;
        iterador->valor = -1;
        // Inicialmente representa o fim da lista, marcado pelo valor -1.
        for (int i = 0; i < this->ocupacao_matriz; i++)
        {
            if (this->matriz_adjacencia[identificador][i].relacao)
            {
                No_inteiro *buffer = new No_inteiro;
                buffer->valor = matriz_adjacencia[identificador][i].identificador_coluna;
                buffer->prox = iterador;
                iterador = buffer;
                num_IDs++;
            }
        }
        int *retorno = new int[num_IDs + 1];
        for (int i = 0; i <= num_IDs; i++)
        {
            retorno[i] = iterador->valor;
            No_inteiro *buffer = iterador;
            iterador = iterador->prox;
            delete buffer;
        }
        return retorno;
    }
    else
    {
        int num_IDs = 0;
        No_inteiro *iterador = new No_inteiro;
        iterador->valor = -1;
        // Inicialmente representa o fim da lista, marcado pelo valor -1.
        No_encadeado *iterador_entidades = this->dicionario->get_no_usuario(identificador)->cabeca;
        while (iterador_entidades != nullptr)
        {
            No_inteiro *buffer = new No_inteiro;
            buffer->prox = iterador;
            iterador = buffer;
            iterador->valor = iterador_entidades->identificador;

            iterador_entidades = iterador_entidades->prox;
            num_IDs++;
        }
        int *retorno = new int[num_IDs + 1];
        for (int i = 0; i <= num_IDs; i++)
        {
            retorno[i] = iterador->valor;
            No_inteiro *buffer = iterador;
            iterador = iterador->prox;
            delete buffer;
        }
        return retorno;
    }
}

int Grafo::interesse_de_em(int ident_1, char espec_1, int ident_2, char espec_2) const
{
    if (espec_1 == 'U')
    {
        if (ident_1 >= num_usuarios)
        {
            std::cout << "ERRO: ENTRADA INVALIDA: " << ident_1 << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO GRAFO (" << num_usuarios << ") - interesse_de_em" << std::endl;
            return -2;
        }
    }
    else if (espec_1 == 'T')
    {
        if (ident_1 >= num_temas)
        {
            std::cout << "ERRO: ENTRADA INVALIDA: " << ident_1 << " MAIOR/IGUAL AO NUMERO DE TEMAS NO GRAFO (" << num_temas << ") - interesse_de_em" << std::endl;
            return -2;
        }
    }
    else
    {
        std::cout << "ERRO: ENTRADA INVALIDA: VALOR espec_1 INVALIDO: " << espec_1 << " - interesse_de_em" << std::endl;
        return -2;
    }

    if (espec_2 == 'U')
    {
        if (ident_2 >= num_usuarios)
        {
            std::cout << "ERRO: ENTRADA INVALIDA: " << ident_2 << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO GRAFO (" << num_usuarios << ") - interesse_de_em" << std::endl;
            return -2;
        }
    }
    else if (espec_2 == 'T')
    {
        if (ident_2 >= num_temas)
        {
            std::cout << "ERRO: ENTRADA INVALIDA: " << ident_2 << " MAIOR/IGUAL AO NUMERO DE TEMAS NO GRAFO (" << num_temas << ") - interesse_de_em" << std::endl;
            return -2;
        }
    }
    else
    {
        std::cout << "ERRO: ENTRADA INVALIDA: VALOR espec_2 INVALIDO: " << espec_2 << " - interesse_de_em" << std::endl;
        return -2;
    }
    /*
    =====================================
      TRATAMENTO DAS ENTRADAS COMPLETO
    =====================================
    */
    if (this->representacao == 'M')
    {
        if (espec_1 == 'U')
        {
            ident_1 = dicionario->get_indice_usuario(ident_1);
        }
        else
        {
            ident_1 = dicionario->get_indice_tema(ident_1);
        }
        if (espec_2 == 'U')
        {
            ident_2 = dicionario->get_indice_usuario(ident_2);
        }
        else
        {
            ident_2 = dicionario->get_indice_tema(ident_2);
        }
        if (this->matriz_adjacencia[ident_1][ident_2].relacao)
        {
            return 1;
        }
        return 0;
    }
    else
    {
        Raiz_no *entidade_1;
        if (espec_1 == 'U')
        {
            entidade_1 = this->dicionario->get_no_usuario(ident_1);
        }
        else
        {
            entidade_1 = this->dicionario->get_no_tema(ident_1);
        }
        if (entidade_1 == nullptr)
        {
            std::cout << "ERRO: ENTIDADE COM INDICE " << ident_1 << " NAO ESTA RELACIONADO A UM NO - interesse_de_em" << std::endl;
            return -2;
        }
        No_encadeado *iterador = entidade_1->cabeca;
        while (iterador != nullptr)
        {
            if (iterador->identificador == ident_2 && iterador->especializacao == espec_2)
            {
                return 1;
            }
            iterador = iterador->prox;
        }
        return 0;
    }
}

int Grafo::relacao_seguimento_de(int ident_1, int ident_2) const
{
    if (ident_1 >= num_usuarios)
    {
        std::cout << "ERRO: ENTRADA INVALIDA: " << ident_1 << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO GRAFO (" << num_usuarios << ") - relacao_seguimento_de" << std::endl;
        return -2;
    }
    if (ident_2 >= num_usuarios)
    {
        std::cout << "ERRO: ENTRADA INVALIDA: " << ident_2 << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO GRAFO (" << num_usuarios << ") - relacao_seguimento_de" << std::endl;
        return -2;
    }

    int ida = interesse_de_em(ident_1, 'U', ident_2, 'U');
    int volta = interesse_de_em(ident_2, 'U', ident_1, 'U');

    if (ida < 0 || volta < 0)
    {
        std::cout << "AVISO: HOUVE UM ERRO AO CALCULAR RELACAO DE SEGUIMENTO ENTRE " << ident_1 << " E " << ident_2 << " - relacao_seguimento_de" << std::endl;
        return -2;
    }

    return ida + (2 * volta);
}

int *Grafo::IDs_amigos_de(int ident) const
{
    if (ident >= num_usuarios)
    {
        std::cout << "ERRO: ENTRADA INVALIDA: " << ident << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO GRAFO (" << num_usuarios << ") - IDs_amigos_de" << std::endl;
        return nullptr;
    }

    int num_IDs = 0;
    No_inteiro *iterador = new No_inteiro;
    iterador->valor = -1;

    for (int i = 0; i < num_usuarios; i++)
    {
        if (relacao_seguimento_de(ident, i) == 3)
        {
            No_inteiro *buffer = new No_inteiro;
            buffer->prox = iterador;
            iterador = buffer;
            iterador->valor = i;
            num_IDs++;
        }
    }
    int *retorno = new int[num_IDs + 1];
    for (int i = 0; i <= num_IDs; i++)
    {
        retorno[i] = iterador->valor;
        No_inteiro *buffer = iterador;
        iterador = iterador->prox;
        delete buffer;
    }
    return retorno;
}

int Grafo::num_interessados_em(int ident) const
{
    if (ident >= num_temas)
    {
        std::cout << "ERRO: ENTRADA INVALIDA: " << ident << " MAIOR/IGUAL AO NUMERO DE TEMAS NO GRAFO (" << num_temas << ") - num_interessados_em" << std::endl;
        return -2;
    }
    int retorno = 0;
    if (this->representacao == 'M')
    {
        ident = dicionario->get_indice_tema(ident);
        for (int i = 0; i < this->ocupacao_matriz; i++)
        {
            if (this->matriz_adjacencia[i][ident].relacao)
            {
                std::cout<<"Alguem segue! - num_interessados_em"<<std::endl;
                retorno++;
            }
        }
        return retorno;
    }
    else
    {
        for (int i = 0; i < num_usuarios; i++)
        {
            if (interesse_de_em(i, 'U', ident, 'T') == 1)
            {
                retorno++;
            }
        }
        return retorno;
    }
}

void Grafo::print_grafo() const{
    std::cout<<"========================"<<std::endl;
    std::cout<<"Representacao: ";
    if(representacao == 'M'){
        std::cout<<"MATRIZ "<<std::endl<<std::endl;

        std::cout<<"   ";
        for(int i=0; i<ocupacao_matriz; i++){
            if(matriz_adjacencia[0][i].espec_coluna == 'U'){
                std::cout<<" "<<matriz_adjacencia[0][i].identificador_coluna<<" ";
            }
            else{
                std::cout<<" "<<matriz_adjacencia[0][i].identificador_coluna<<" ";
            }
        }
        std::cout<<std::endl;
        for(int i=0; i<ocupacao_matriz; i++){
            if(matriz_adjacencia[i][0].espec_coluna == 'U'){
                std::cout<<" "<<matriz_adjacencia[i][0].identificador_linha<<" ";
            }
            else{
                std::cout<<" "<<matriz_adjacencia[i][0].identificador_linha<<" ";
            }
            for(int z=0; z<ocupacao_matriz; z++){
                std::cout<<" "<<matriz_adjacencia[i][z].relacao<<" ";
            }
            std::cout<<" "<<matriz_adjacencia[i][0].espec_linha<<" "<<std::endl;
        }
        std::cout<<"   ";
        for(int i=0; i<ocupacao_matriz; i++){
            if(matriz_adjacencia[0][i].espec_coluna == 'U'){
                std::cout<<" U ";
            }
            else{
                std::cout<<" T ";
            }
        }
        std::cout<<std::endl;
        std::cout<<"========================"<<std::endl;
    }
    else if(representacao == 'L'){
        std::cout<<"LISTA"<<std::endl<<std::endl;
        Raiz_no* raiz_iterador = lista_adjacencia_head;
        No_encadeado* iterador_lista;
        while(raiz_iterador != nullptr){
            std::cout<<raiz_iterador->especializacao<<" "<<raiz_iterador->identificador;
            iterador_lista = raiz_iterador->cabeca;
            while(iterador_lista != nullptr){
                std::cout<<" --- "<<iterador_lista->especializacao<<" "<<iterador_lista->identificador;
                iterador_lista = iterador_lista->prox;
            }
            std::cout<<std::endl<<" | "<<std::endl;
            raiz_iterador = raiz_iterador->prox;
        }
    }
    else{
        std::cout<<"INVALIDA"<<std::endl;
        return;
    }
}

