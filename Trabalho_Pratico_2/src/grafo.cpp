#include "grafo.hpp"

void limpar_lista(Raiz_no *raiz_head)
{
    while (raiz_head != nullptr)
    {
        No_encadeado *buffer = raiz_head->cabeca;
        while (buffer != nullptr)
        {
            No_encadeado* novo_buffer = buffer;
            buffer = buffer->prox;
            delete novo_buffer;
        }
        
        Raiz_no *raiz_buffer = raiz_head->prox;
        delete raiz_head;
        raiz_head = raiz_buffer;
    }
}

Grafo::Grafo(char representacao, char especializacao, Dicionario *dicionario) : representacao(representacao), especializacao(especializacao), dicionario(dicionario)
{
    this->tamanho_matriz = 1;
    this->ocupacao_matriz = 0;

    this->matriz_adjacencia = nullptr;

    this->lista_adjacencia_head = nullptr;
    this->lista_adjacencia_usuario_end = nullptr;
    this->lista_adjacencia_tail = nullptr;
}
Grafo::~Grafo()
{
    if (this->representacao == 'M')
    {
        for (int i = 0; i < this->tamanho_matriz; i++)
        {
            delete matriz_adjacencia[i];
        }
        delete matriz_adjacencia;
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
        int num_entidades = this->dicionario->get_num_usuarios() + this->dicionario->get_num_temas();
        this->matriz_adjacencia = new bool *[num_entidades];
        for (int i = 0; i < num_entidades; i++)
        {
            matriz_adjacencia[i] = new bool[num_entidades]{false};
        }
        while (this->lista_adjacencia_head != nullptr)
        {
            No_encadeado *buffer = this->lista_adjacencia_head->cabeca;
            if (buffer == nullptr)
            {
                Raiz_no *raiz_buffer = this->lista_adjacencia_head->prox;
                delete this->lista_adjacencia_head;
                this->lista_adjacencia_head = raiz_buffer;
                continue;
            }
            while (buffer->prox != nullptr)
            {
                if (this->lista_adjacencia_head->identificador > num_entidades)
                {
                    std::cout << "ERRO: IDENTIFICADOR " << this->lista_adjacencia_head->identificador << " DE ENTIDADE EXCEDE NUMERO DE ENTIDADES DO DICIONARIO (" << num_entidades << ") - mudar_representacao" << std::endl;
                    return;
                }
                if (buffer->identificador > num_entidades)
                {
                    std::cout << "ERRO: IDENTIFICADOR " << buffer->identificador << " DE ENTIDADE EXCEDE NUMERO DE ENTIDADES DO DICIONARIO (" << num_entidades << ") - mudar_representacao" << std::endl;
                    return;
                }
                matriz_adjacencia[this->lista_adjacencia_head->identificador][buffer->identificador] = true;
                buffer = buffer->prox;
            } // BUFFER AGORA E O ULTIMO NO DA LISTA
            while (buffer != nullptr)
            {
                No_encadeado *novo_buffer = buffer->prev;
                delete buffer;
                buffer = novo_buffer;
            }
            Raiz_no *raiz_buffer = this->lista_adjacencia_head->prox;
            delete this->lista_adjacencia_head;
            this->lista_adjacencia_head = raiz_buffer;
        }
        this->lista_adjacencia_tail = nullptr;
        this->lista_adjacencia_usuario_end = nullptr;
    }
    else if (nova_representacao == 'L')
    {
        int num_entidades = this->dicionario->get_num_usuarios() + this->dicionario->get_num_temas();
        bool encontrou_qualquer_relacao = false; // REFERENTE A MATRIZ INTEIRA

        bool passaram_todos_usuarios = false;
        Raiz_no *ultimo_usuario;

        Raiz_no *iterador_raiz;
        No_encadeado *iterador_no;

        for (int i = 0; i < num_entidades; i++)
        {
            bool encontrou_relacao = false; // REFERENTE A LINHA DA MATRIZ
            for (int z = 0; z < num_entidades; z++)
            {
                if (matriz_adjacencia[i][z])
                {
                    No_encadeado *buffer_no = new No_encadeado;
                    if (i < this->dicionario->get_num_usuarios())
                    {
                        buffer_no->identificador = i;
                        buffer_no->especializacao = 'U';
                    }
                    else
                    {
                        buffer_no->identificador = (i - this->dicionario->get_num_usuarios());
                        buffer_no->especializacao = 'T';
                    }

                    if (!encontrou_relacao)
                    {
                        iterador_no = buffer_no;

                        Raiz_no *buffer = new Raiz_no;
                        if (i < this->dicionario->get_num_usuarios())
                        {
                            buffer->identificador = i;
                            buffer->especializacao = 'U';
                            ultimo_usuario = buffer;
                        }
                        else
                        {
                            buffer->identificador = (i - this->dicionario->get_num_usuarios());
                            buffer->especializacao = 'T';
                            if (!passaram_todos_usuarios)
                            {
                                this->lista_adjacencia_usuario_end = ultimo_usuario;
                                passaram_todos_usuarios = true;
                            }
                        }
                        buffer->cabeca = buffer_no;

                        if (!encontrou_qualquer_relacao)
                        {
                            iterador_raiz = buffer;
                            this->lista_adjacencia_head = buffer;
                            encontrou_qualquer_relacao = true;
                        }
                        else
                        {
                            iterador_raiz->prox = buffer;
                            iterador_raiz = buffer;
                        }
                        encontrou_relacao = true;
                    }
                    else
                    {
                        iterador_no->prox = buffer_no;
                        iterador_no = buffer_no;
                    }
                }
            }
            delete this->matriz_adjacencia[i];
        }
        delete matriz_adjacencia;
    }
    else
    {
        std::cout << "ERRO: ENTRADA INVALIDA: " << nova_representacao << " - mudar_representacao" << std::endl;
    }
}

void Grafo::add_entidade(int identificador, char especializacao)
{
    if (identificador < 0)
    {
        std::cout << "INDICE PASSADO INVALIDO (INDICE < 0) - add_entidade" << std::endl;
        return;
    }
    if (this->especializacao == 'T')
    { // MATRIZ DE TEMAS
        if (this->representacao == 'M')
        {
            if (this->ocupacao_matriz == 0)
            {
                this->matriz_adjacencia = new bool *[1];
                this->matriz_adjacencia[0] = new bool[1]{false};
            }
            if (this->ocupacao_matriz == this->tamanho_matriz)
            {
                bool **buffer = new bool *[this->tamanho_matriz * 2];
                for (int i = 0; i < this->tamanho_matriz * 2; i++)
                {
                    buffer[i] = new bool[this->tamanho_matriz * 2]{false};
                    for (int z = 0; (z < this->tamanho_matriz) && (i < this->tamanho_matriz); z++)
                    {
                        buffer[i][z] = this->matriz_adjacencia[i][z];
                    }
                    if (i < this->tamanho_matriz)
                    {
                        delete this->matriz_adjacencia[i];
                    }
                }
                delete this->matriz_adjacencia;
                this->matriz_adjacencia = buffer;
                this->tamanho_matriz *= 2;
            } // REDIMENSAO FEITA, CASO NECESSARIO
            if (especializacao == 'U')
            {
                bool *buffer = this->matriz_adjacencia[this->dicionario->get_num_temas() + this->dicionario->get_num_usuarios()]; // PROXIMO VETOR DE BOOLS LIVRE
                for (int i = (this->dicionario->get_num_temas() + this->dicionario->get_num_usuarios()); i > this->dicionario->get_num_usuarios(); i--)
                {
                    matriz_adjacencia[i] = matriz_adjacencia[i - 1]; // SHIFT DE VETORES
                }
                matriz_adjacencia[this->dicionario->get_num_usuarios()] = buffer;
            } // NOTA: SÓ FUNCIONA CASO DICIONARIO->GET_NUM_USUARIOS SEJA INCREMENTADO APÓS A INSERÇÃO NA MATRIZ
            this->ocupacao_matriz++;
        }
        else if (this->representacao == 'L')
        {
            if (this->lista_adjacencia_head == nullptr)
            {
                this->lista_adjacencia_head = new Raiz_no;
                this->lista_adjacencia_head->identificador = identificador;
                this->lista_adjacencia_head->especializacao = especializacao;
                this->lista_adjacencia_tail = this->lista_adjacencia_head;
                if (especializacao == 'U')
                {
                    this->lista_adjacencia_usuario_end = this->lista_adjacencia_head;
                } // PRIMEIRA ENTIDADE DA LISTA INSERIDA
                return;
            }
            if (this->lista_adjacencia_usuario_end == nullptr)
            {
                if (especializacao == 'U')
                {
                    Raiz_no *buffer = new Raiz_no;
                    buffer->identificador = identificador;
                    buffer->especializacao = especializacao;
                    buffer->prox = this->lista_adjacencia_head;
                    this->lista_adjacencia_head = buffer;
                    this->lista_adjacencia_usuario_end = buffer; // PRIMEIRO USUARIO INSERIDO, USUARIO_END APONTA CORRETAMENTE
                }
                else if (especializacao == 'T')
                {
                    this->lista_adjacencia_tail->prox = new Raiz_no;
                    this->lista_adjacencia_tail = this->lista_adjacencia_tail->prox;
                    this->lista_adjacencia_tail->identificador = identificador;
                    this->lista_adjacencia_tail->especializacao = especializacao;
                }
                return;
            }
            if (especializacao == 'U')
            {
                Raiz_no *buffer = new Raiz_no;
                buffer->prox = this->lista_adjacencia_usuario_end->prox;
                this->lista_adjacencia_usuario_end->prox = buffer;
                this->lista_adjacencia_usuario_end = buffer;
                buffer->especializacao = especializacao;
                buffer->identificador = identificador;
            }
            else if (especializacao == 'T')
            {
                this->lista_adjacencia_tail->prox = new Raiz_no;
                this->lista_adjacencia_tail = this->lista_adjacencia_tail->prox;
                this->lista_adjacencia_tail->identificador = identificador;
                this->lista_adjacencia_tail->especializacao = especializacao;
            }
        }
    }
    else if (this->especializacao == 'S')
    { // MATRIZ SOCIAL
        if (this->representacao == 'M')
        {
            if (this->ocupacao_matriz == 0)
            {
                this->matriz_adjacencia = new bool *[1];
                this->matriz_adjacencia[0] = new bool[1]{false};
            }
            if (this->ocupacao_matriz == this->tamanho_matriz)
            {
                bool **buffer = new bool *[this->tamanho_matriz * 2];
                for (int i = 0; i < this->tamanho_matriz * 2; i++)
                {
                    buffer[i] = new bool[this->tamanho_matriz * 2]{false};
                    for (int z = 0; (z < this->tamanho_matriz) && (i < this->tamanho_matriz); z++)
                    {
                        buffer[i][z] = this->matriz_adjacencia[i][z];
                    }
                    if (i < this->tamanho_matriz)
                    {
                        delete this->matriz_adjacencia[i];
                    }
                }
                delete this->matriz_adjacencia;
                this->matriz_adjacencia = buffer;
                this->tamanho_matriz *= 2;
            } // REDIMENSAO FEITA, CASO NECESSARIO
            this->ocupacao_matriz++;
        }
        else if (this->representacao = 'L')
        {
            if (this->lista_adjacencia_head == nullptr)
            {
                this->lista_adjacencia_head = new Raiz_no;
                this->lista_adjacencia_head->identificador = identificador;
                this->lista_adjacencia_head->especializacao = especializacao;
                this->lista_adjacencia_tail = this->lista_adjacencia_head;
                return; // PRIMEIRA ENTIDADE DA LISTA INSERIDA
            }
            this->lista_adjacencia_tail->prox = new Raiz_no;
            this->lista_adjacencia_tail = this->lista_adjacencia_tail->prox;
            this->lista_adjacencia_tail->identificador = identificador;
            this->lista_adjacencia_tail->especializacao = especializacao;
        }
    }
}

void Grafo::set_relacao(int ident_1, char espec_1, int ident_2, char espec_2, bool relacao)
{
    if (espec_1 == 'U')
    {
        if (ident_1 >= this->dicionario->get_num_usuarios())
        {
            std::cout << "ERRO: ENTRADA INVALIDA: " << ident_1 << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO DICIONARIO (" << this->dicionario->get_num_usuarios() << ") - set_relacao" << std::endl;
            return;
        }
    }
    else if (espec_1 == 'T')
    {
        if (ident_1 >= this->dicionario->get_num_temas())
        {
            std::cout << "ERRO: ENTRADA INVALIDA: " << ident_1 << " MAIOR/IGUAL AO NUMERO DE TEMAS NO DICIONARIO (" << this->dicionario->get_num_temas() << ") - set_relacao" << std::endl;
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
        if (ident_2 >= this->dicionario->get_num_usuarios())
        {
            std::cout << "ERRO: ENTRADA INVALIDA: " << ident_2 << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO DICIONARIO (" << this->dicionario->get_num_usuarios() << ") - set_relacao" << std::endl;
            return;
        }
    }
    else if (espec_2 == 'T')
    {
        if (ident_2 >= this->dicionario->get_num_usuarios())
        {
            std::cout << "ERRO: ENTRADA INVALIDA: " << ident_2 << " MAIOR/IGUAL AO NUMERO DE TEMAS NO DICIONARIO (" << this->dicionario->get_num_temas() << ") - set_relacao" << std::endl;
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
        if (espec_1 == 'T')
        {
            ident_1 += this->dicionario->get_num_usuarios();
        }
        if (espec_2 == 'T')
        {
            ident_2 += this->dicionario->get_num_usuarios();
        }

        if (this->matriz_adjacencia[ident_1][ident_2] == relacao)
        {
            std::cout << "AVISO: RELACAO ENTRE " << ident_1 << " E " << ident_2 << " JA ERA IGUAL A " << relacao << " - set_relacao" << std::endl;
            return;
        }
        this->matriz_adjacencia[ident_1][ident_2] = relacao;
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
                iterador->prox->prev = iterador->prev;
                delete iterador;
                return;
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
            iterador = iterador->prox;
            iterador->identificador = ident_2;
            iterador->especializacao = espec_2;
        }
    }
}

int *Grafo::IDs_seguidores_de(int identificador) const
{
    if (identificador >= this->dicionario->get_num_usuarios())
    {
        std::cout << "ERRO: ENTRADA INVALIDA: " << identificador << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO DICIONARIO (" << this->dicionario->get_num_usuarios() << ") - IDs_seguidores_de" << std::endl;
        return nullptr;
    }
    if (this->representacao == 'M')
    {
        int num_IDs = 0;
        No_inteiro *iterador = new No_inteiro;
        iterador->valor = -1;
        // Inicialmente representa o fim da lista, marcado pelo valor -1.
        for (int i = 0; i < this->ocupacao_matriz; i++)
        {
            if (this->matriz_adjacencia[i][identificador])
            {
                No_inteiro *buffer = new No_inteiro;
                buffer->prox = iterador;
                iterador = buffer;
                iterador->valor = i;
                num_IDs++;
            }
            int retorno[num_IDs + 1];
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
            int retorno[1];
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
        int retorno[num_IDs + 1];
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
    if (identificador >= this->dicionario->get_num_usuarios())
    {
        std::cout << "ERRO: ENTRADA INVALIDA: " << identificador << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO DICIONARIO (" << this->dicionario->get_num_usuarios() << ") - IDs_seguidos_por" << std::endl;
        return nullptr;
    }
    if (this->representacao == 'M')
    {
        int num_IDs = 0;
        No_inteiro *iterador = new No_inteiro;
        iterador->valor = -1;
        // Inicialmente representa o fim da lista, marcado pelo valor -1.
        for (int i = 0; i < this->ocupacao_matriz; i++)
        {
            if (this->matriz_adjacencia[identificador][i])
            {
                No_inteiro *buffer = new No_inteiro;
                buffer->valor = i;
                buffer->prox = iterador;
                iterador = buffer;
                num_IDs++;
            }
        }
        int retorno[num_IDs + 1];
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
        int retorno[num_IDs + 1];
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
        if (ident_1 >= this->dicionario->get_num_usuarios())
        {
            std::cout << "ERRO: ENTRADA INVALIDA: " << ident_1 << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO DICIONARIO (" << this->dicionario->get_num_usuarios() << ") - interesse_de_em" << std::endl;
            return -2;
        }
    }
    else if (espec_1 == 'T')
    {
        if (ident_1 >= this->dicionario->get_num_temas())
        {
            std::cout << "ERRO: ENTRADA INVALIDA: " << ident_1 << " MAIOR/IGUAL AO NUMERO DE TEMAS NO DICIONARIO (" << this->dicionario->get_num_temas() << ") - interesse_de_em" << std::endl;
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
        if (ident_2 >= this->dicionario->get_num_usuarios())
        {
            std::cout << "ERRO: ENTRADA INVALIDA: " << ident_2 << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO DICIONARIO (" << this->dicionario->get_num_usuarios() << ") - interesse_de_em" << std::endl;
            return -2;
        }
    }
    else if (espec_2 == 'T')
    {
        if (ident_2 >= this->dicionario->get_num_temas())
        {
            std::cout << "ERRO: ENTRADA INVALIDA: " << ident_2 << " MAIOR/IGUAL AO NUMERO DE TEMAS NO DICIONARIO (" << this->dicionario->get_num_temas() << ") - interesse_de_em" << std::endl;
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
        if (espec_1 == 'T')
        {
            ident_1 += this->dicionario->get_num_usuarios();
        }
        if (espec_2 == 'T')
        {
            ident_2 += this->dicionario->get_num_usuarios();
        }
        if (this->matriz_adjacencia[ident_1][ident_2])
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
            if (iterador->identificador == ident_2)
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
    if (ident_1 >= this->dicionario->get_num_usuarios())
    {
        std::cout << "ERRO: ENTRADA INVALIDA: " << ident_1 << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO DICIONARIO (" << this->dicionario->get_num_usuarios() << ") - relacao_seguimento_de" << std::endl;
        return -2;
    }
    if (ident_2 >= this->dicionario->get_num_usuarios())
    {
        std::cout << "ERRO: ENTRADA INVALIDA: " << ident_2 << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO DICIONARIO (" << this->dicionario->get_num_usuarios() << ") - relacao_seguimento_de" << std::endl;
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
    if (ident >= this->dicionario->get_num_usuarios())
    {
        std::cout << "ERRO: ENTRADA INVALIDA: " << ident << " MAIOR/IGUAL AO NUMERO DE USUARIOS NO DICIONARIO (" << this->dicionario->get_num_usuarios() << ") - IDs_amigos_de" << std::endl;
        return nullptr;
    }

    int num_IDs = 0;
    No_inteiro *iterador = new No_inteiro;
    iterador->valor = -1;

    for (int i = 0; i < this->dicionario->get_num_usuarios(); i++)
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
    int retorno[num_IDs + 1];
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
    if (ident >= this->dicionario->get_num_temas())
    {
        std::cout << "ERRO: ENTRADA INVALIDA: " << ident << " MAIOR/IGUAL AO NUMERO DE TEMAS NO DICIONARIO (" << this->dicionario->get_num_temas() << ") - num_interessados_em" << std::endl;
        return;
    }
    int retorno = 0;
    if (this->representacao == 'M')
    {
        for (int i = 0; i < this->ocupacao_matriz; i++)
        {
            if (this->matriz_adjacencia[i][ident + this->dicionario->get_num_usuarios()])
            {
                retorno++;
            }
        }
        return retorno;
    }
    else
    {
        Raiz_no *iterador_raiz = this->dicionario->get_no_usuario(0);
        if (iterador_raiz == nullptr)
        {
            std::cout << "AVISO: NENHUM USUARIO FOI INSERIDO NO SISTEMA, NUMERO DE SEGUIDORES DE " << ident << " TRIVIAL = 0 - num_interessados_em" << std::endl;
            return 0;
        }
        for (int i = 0; i < this->ocupacao_matriz; i++)
        {
            if (interesse_de_em(i, 'U', ident, 'T') == 1)
            {
                retorno++;
            }
        }
        return retorno;
    }
}