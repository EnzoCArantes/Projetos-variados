#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class Vertice;
struct L_E_Vertice{
    L_E_Vertice* prox;
    Vertice* vertice;
    int distancia = -1;
};

class Vertice{
private:
    int id, t_abertura, t_fechamento;
    char cor;
    L_E_Vertice* vizinhanca_head,* vizinhanca_tail;
    Vertice* pai;
public:
    static int num_vertices;
    int get_id() const;
    int get_t_abertura() const;
    int get_t_fechamento() const;
    char get_cor() const;
    L_E_Vertice* get_vizinhanca() const;
    Vertice* get_pai() const;

    void set_t_abertura(int tempo);
    void set_t_fechamento(int tempo);
    void set_cor(char cor);
    void add_vizinho(Vertice* vizinho, unsigned int distancia);
    void set_pai(Vertice* pai);

    Vertice();
    ~Vertice();
};

Vertice::Vertice():t_abertura(-1), t_fechamento(-1), cor('b'), vizinhanca_head(nullptr), vizinhanca_tail(nullptr), pai(nullptr){
    num_vertices++;
    id = num_vertices;
}
Vertice::~Vertice(){
    L_E_Vertice* iterador_vizinhanca = vizinhanca_head;
    while(iterador_vizinhanca != nullptr){
        L_E_Vertice* iterador_buffer = iterador_vizinhanca;
        iterador_vizinhanca = iterador_vizinhanca->prox;
        delete iterador_buffer;
    }
}

int Vertice::get_id() const{
    return id;
}
int Vertice::get_t_abertura() const{
    return t_abertura;
}
int Vertice::get_t_fechamento() const{
    return t_fechamento;
}
char Vertice::get_cor() const{
    return cor;
}
L_E_Vertice* Vertice::get_vizinhanca() const{
    return vizinhanca_head;
}
Vertice* Vertice::get_pai() const{
    return pai;
}
void Vertice::set_t_abertura(int tempo){
    if(tempo < -1){
        std::cout<<"Erro: Tempo < -1 - Vertice::set_t_abertura"<<std::endl;
        return;
    }
    t_abertura = tempo;
}
void Vertice::set_t_fechamento(int tempo){
    if(tempo < -1){
        std::cout<<"Erro: Tempo < -1 - Vertice::set_t_fechamento"<<std::endl;
        return;
    }
    t_fechamento = tempo;
}
void Vertice::set_cor(char cor){
    if((cor != 'b') && (cor != 'c') && (cor != 'p') && (cor != 'M')){
        std::cout<<"Erro: Cor invalida - Vertice::set_cor"<<std::endl;
        return;
    }
    this->cor = cor;
}
void Vertice::add_vizinho(Vertice* vizinho,unsigned int distancia){
    if(vizinho == nullptr){
        std::cout<<"Erro: Vizinho nullptr - Vertice::add_vizinho"<<std::endl;
        return;
    }
    L_E_Vertice* buffer = new L_E_Vertice;
    if(vizinhanca_head == nullptr){
        vizinhanca_head = buffer;
        vizinhanca_tail = buffer;
        buffer->vertice = vizinho;
        buffer->prox = nullptr;
        buffer->distancia = distancia;
    }
    else{
        vizinhanca_tail->prox = buffer;
        vizinhanca_tail = buffer;
        buffer->vertice = vizinho;
        buffer->prox = nullptr;
        buffer->distancia = distancia;
    }
}
void Vertice::set_pai(Vertice* pai){
    /*
    if(pai == nullptr){
        std::cout<<"Erro: Pai nullptr - Vertice::set_pai"<<std::endl;
        return; 
    }
    */
    //Nao tem como identificar se essa operacao e feita por DFS_init ou outra funcao (Pelo menos do jeito que esta escrita agora)
    this->pai = pai;
}

void DFS_init(Vertice* atual){
    if(atual == nullptr){
        std::cout<<"Erro: Vertice nullptr - DFS_init"<<std::endl;
        return;
    }
    if(atual->get_cor() == 'M'){
        return;
    }
    L_E_Vertice* iterador_vizinhanca = atual->get_vizinhanca();

    atual->set_cor('M');
    while(iterador_vizinhanca != nullptr){
        DFS_init(iterador_vizinhanca->vertice);
        iterador_vizinhanca = iterador_vizinhanca->prox;
    }
    atual->set_cor('b');
    atual->set_pai(nullptr);
    atual->set_t_abertura(-1);
    atual->set_t_fechamento(-1); 
}


struct tupla_heap{
    unsigned int distancia = ((((unsigned int)(2e31))-1)<<1)+1;
    int id = -1;
};

class min_heap{
private:
    int* vetor_indices;
    tupla_heap* vetor_distancias;
    int tamanho_vetor, ocupacao_vetor;
public:
    min_heap();
    min_heap(int tamanho_vetor);

    int pop_min();
    void inserir(int id, unsigned int distancia);
    void set_distancia(int id, unsigned int distancia);

    int get_ocupacao() const;
    void print_heap() const;
};

min_heap::min_heap():vetor_distancias(nullptr), vetor_indices(nullptr), tamanho_vetor(-1), ocupacao_vetor(-1){};
min_heap::min_heap(int tamanho_vetor):tamanho_vetor(tamanho_vetor), ocupacao_vetor(0){
    vetor_distancias = new tupla_heap[(2*tamanho_vetor)-1];
    vetor_indices = new int[tamanho_vetor];
}

int min_heap::pop_min(){
    if(ocupacao_vetor <= 0){
        cout<<"Erro: Tentativa de poppar valor em heap vazio - min_heap::pop_min"<<endl;
        return 0;
    }

    int retorno = vetor_distancias->id;

    vetor_indices[(vetor_distancias->id)-1] = -1; //Inutiliza memoria do indice desse no, uma vez que ele nao vai mais ser usado

    vetor_distancias->distancia = vetor_distancias[ocupacao_vetor-1].distancia;
    vetor_distancias->id = vetor_distancias[ocupacao_vetor-1].id; //Faz o 1o no ser o mais a esquerda de todos para que o heap possa ser consertado

    vetor_indices[(vetor_distancias[ocupacao_vetor-1].id)-1] = -1;
    vetor_distancias[ocupacao_vetor-1].distancia = ((((unsigned int)(2e31))-1)<<1)+1;
    vetor_distancias[ocupacao_vetor-1].id = -1;

    int indice = 0;
    while(indice < tamanho_vetor){
        int indice_esquerdo = (2*indice)+1, indice_direito = (2*indice)+2;

        if((vetor_distancias[indice].distancia > vetor_distancias[indice_esquerdo].distancia) || (vetor_distancias[indice].distancia > vetor_distancias[indice_direito].distancia)){
            //Maior que algum dos filhos, ainda tem coisa para consertar
            if(vetor_distancias[indice_esquerdo].distancia <= vetor_distancias[indice_direito].distancia){
                //Filho esquerdo e menor ou igual ao direito
                unsigned int dist_buffer;
                int id_buffer;
                dist_buffer = vetor_distancias[indice].distancia;
                id_buffer = vetor_distancias[indice].id;

                vetor_distancias[indice].distancia = vetor_distancias[indice_esquerdo].distancia;
                vetor_distancias[indice].id = vetor_distancias[indice_esquerdo].id;
                vetor_indices[(vetor_distancias[indice_esquerdo].id)-1] = indice;

                vetor_distancias[indice_esquerdo].distancia = dist_buffer;
                vetor_distancias[indice_esquerdo].id = id_buffer;
                indice = indice_esquerdo;
                continue;
            }
            else{
                //Filho direito menor que o esquerdo
                unsigned int dist_buffer;
                int id_buffer;
                dist_buffer = vetor_distancias[indice].distancia;
                id_buffer = vetor_distancias[indice].id;

                vetor_distancias[indice].distancia = vetor_distancias[indice_direito].distancia;
                vetor_distancias[indice].id = vetor_distancias[indice_direito].id;
                vetor_indices[(vetor_distancias[indice_direito].id)-1] = indice;

                vetor_distancias[indice_direito].distancia = dist_buffer;
                vetor_distancias[indice_direito].id = id_buffer;
                indice = indice_direito;
                continue;
            }
        }
        else{
            //Menor que ambos dos filhos, heap foi consertado
            break;
        }
    }

    vetor_indices[(vetor_distancias[indice].id)-1] = indice;
    ocupacao_vetor--;

    return retorno;
}

void min_heap::inserir(int id, unsigned int distancia){
    if(id < 0){
        cout<<"Erro: Id < 0 - min_heap::inserir"<<endl;
        return;
    }
    if(id > tamanho_vetor){
        cout<<"Erro: ID > tamanho_vetor - min_heap::inserir"<<endl;
        return;
    }
    if(ocupacao_vetor >= tamanho_vetor){
        cout<<"Erro: Vetor em ocupacao maxima - min_heap::inserir"<<endl;
        return;
    }

    vetor_distancias[ocupacao_vetor].id = id;
    vetor_distancias[ocupacao_vetor].distancia = distancia;
    
    int indice = ocupacao_vetor;
    while(indice >= 0){
        if(vetor_distancias[(indice-1)/2].distancia > distancia){
            //Sou menor que meu pai, vou trocar de lugar com ele
            vetor_distancias[indice].distancia = vetor_distancias[(indice-1)/2].distancia;
            vetor_distancias[indice].id = vetor_distancias[(indice-1)/2].id;
            vetor_indices[(vetor_distancias[(indice-1)/2].id)-1] = indice;

            vetor_distancias[(indice-1)/2].distancia = distancia;
            vetor_distancias[(indice-1)/2].id = id;

            indice = (indice-1)/2;
        }
        else{
            //Sou maior ou igual ao meu pai, heap ok
            break;
        }
    }
    vetor_indices[id-1] = indice;
    ocupacao_vetor++;
}

void min_heap::set_distancia(int id, unsigned int distancia){
    if(id < 0){
        cout<<"Erro: Id < 0 - min_heap::set_distancia"<<endl;
        return;
    }
    if(id > tamanho_vetor){
        cout<<"Erro: ID > tamanho_vetor - min_heap::set_distancia"<<endl;
        return;
    }
    int indice = vetor_indices[id-1];
    vetor_distancias[indice].distancia = distancia;

    while(indice < tamanho_vetor){
        int indice_esquerdo = (2*indice)+1, indice_direito = (2*indice)+2;
        if((vetor_distancias[indice].distancia < vetor_distancias[indice_esquerdo].distancia) && (vetor_distancias[indice].distancia < vetor_distancias[indice_direito].distancia)){
            //Sou menor que ambos dos meus filhos, so preciso consertar para cima
            if(vetor_distancias[indice].distancia < vetor_distancias[(indice-1)/2].distancia){
                //Sou menor que meu pai
                unsigned int dist_buffer = vetor_distancias[indice].distancia;
                int id_buffer = vetor_distancias[indice].id;

                vetor_distancias[indice].distancia = vetor_distancias[(indice-1)/2].distancia;
                vetor_distancias[indice].id = vetor_distancias[(indice-1)/2].id;
                vetor_indices[(vetor_distancias[(indice-1)/2].id)-1] = indice;

                vetor_distancias[(indice-1)/2].distancia = dist_buffer;
                vetor_distancias[(indice-1)/2].id = id_buffer;

                indice = (indice-1)/2;
                continue;
            }
            else{
                //Milagre, continuei no lugar certo
                break;
            }
        }
        else{
            //Sou maior que algum dos meus filhos, so preciso consertar para baixo
            if(vetor_distancias[indice_esquerdo].distancia <= vetor_distancias[indice_direito].distancia){
                //Filho esquerdo e menor ou igual a todos
                unsigned int dist_buffer = vetor_distancias[indice].distancia;
                int id_buffer = vetor_distancias[indice].id;

                vetor_distancias[indice].distancia = vetor_distancias[indice_esquerdo].distancia;
                vetor_distancias[indice].id = vetor_distancias[indice_esquerdo].id;
                vetor_indices[(vetor_distancias[indice_esquerdo].id)-1] = indice;

                vetor_distancias[indice_esquerdo].distancia = dist_buffer;
                vetor_distancias[indice_esquerdo].id = id_buffer;
                indice = indice_esquerdo;
                continue;
            }
            else{
                //Filho direito menor que todos
                unsigned int dist_buffer = vetor_distancias[indice].distancia;
                int id_buffer = vetor_distancias[indice].id;

                vetor_distancias[indice].distancia = vetor_distancias[indice_direito].distancia;
                vetor_distancias[indice].id = vetor_distancias[indice_direito].id;
                vetor_indices[(vetor_distancias[indice_direito].id)-1] = indice;

                vetor_distancias[indice_direito].distancia = dist_buffer;
                vetor_distancias[indice_direito].id = id_buffer;
                indice = indice_direito;
                continue;
            }
        }
    }
    vetor_indices[id-1] = indice;
    
}

int min_heap::get_ocupacao() const{
    return ocupacao_vetor;
}

void min_heap::print_heap() const{
    cout<<endl<<"|| ======= ||"<<endl;
    for(int i=0; i<(tamanho_vetor*2)-1; i++){
        cout<<vetor_distancias[i].id<<" | ";
    }
    cout<<endl<<" === Distancias === "<<endl;
    for(int i=0; i<(tamanho_vetor*2)-1; i++){
        cout<<vetor_distancias[i].distancia<<" | ";
    }
    cout<<endl<<" === Indices === "<<endl;
    for(int i=0; i<tamanho_vetor; i++){
        cout<<vetor_indices[i]<<" | ";
    }
    cout<<endl<<"|| ======= ||"<<endl;
}



void Dijkstra_espalhado(min_heap &Heap, unsigned int* distancias_finais, Vertice* vertices, int quant_vertices, Vertice** vertices_iniciais, int quant_vertices_iniciais){
    if(vertices == nullptr){
        cout<<"Erro: Lista de vertices = nullptr - Dijkstra_espalhado"<<endl;
        return;
    }
    if(quant_vertices <= 0){
        cout<<"Erro: Quant de vertices no grafo invalida - Dijkstra_espalhado"<<endl;
        return;
    }
    if(vertices_iniciais == nullptr){
        cout<<"Erro: Lista de vertices iniciais = nullptr - Dijkstra_espalhado"<<endl;
        return;
    }
    if(quant_vertices_iniciais <= 0){
        cout<<"Erro: Quant de vertices iniciais no grafo invalida - Dijkstra_espalhado"<<endl;
        return;
    }

    for(int i=0; i<quant_vertices_iniciais; i++){
        Heap.inserir(vertices_iniciais[i]->get_id(), 0);
        distancias_finais[vertices_iniciais[i]->get_id()-1] = 0;
        vertices_iniciais[i]->set_cor('c');
    }//Inicializa todos os vertices iniciais como cinza, alem de seus vizinhos.

    int ID_atual = 0;
    while(Heap.get_ocupacao() > 0){
        Heap.print_heap();
        ID_atual = Heap.pop_min();
        cout<<endl<<"POPPOU O ID "<<ID_atual<<endl;
        L_E_Vertice* vizinhanca = vertices[ID_atual-1].get_vizinhanca();
        while(vizinhanca != nullptr){
            cout<<endl<<"VERIFICANDO VIZINHANCA = "<<vizinhanca->vertice->get_id()<<endl;
            if(distancias_finais[vizinhanca->vertice->get_id()-1] > (distancias_finais[ID_atual-1] + vizinhanca->distancia)){
                //Na verdade encontrei um caminho mais curto para chegar nesse vertice
                if(vizinhanca->vertice->get_cor() == 'b'){
                    cout<<endl<<"PRIMEIRA VEZ ENCONTRANDO "<<vizinhanca->vertice->get_id()<<endl;
                    Heap.inserir(vizinhanca->vertice->get_id(), (distancias_finais[ID_atual-1]+vizinhanca->distancia));
                    vizinhanca->vertice->set_cor('c');
                }
                else{
                    cout<<endl<<"NOVO MELHOR CAMINHO ENCONTRADO - "<<vizinhanca->vertice->get_id()<<"   "<<(distancias_finais[ID_atual-1]+vizinhanca->distancia)<<endl;
                    Heap.print_heap();
                    Heap.set_distancia(vizinhanca->vertice->get_id(), (distancias_finais[ID_atual-1]+vizinhanca->distancia));
                }
                distancias_finais[vizinhanca->vertice->get_id()-1] = (distancias_finais[ID_atual-1]+vizinhanca->distancia);
                vizinhanca->vertice->set_pai(&(vertices[ID_atual-1]));
            }
            else{
                cout<<endl<<distancias_finais[vizinhanca->vertice->get_id()-1]<<" FOI MENOR OU IGUAL A "<<(distancias_finais[ID_atual-1] + vizinhanca->distancia)<<endl;
            }
            vizinhanca = vizinhanca->prox;
        }
        cout<<endl<<"TERMINOU DE VERIFICAR A VIZINHANCA DO "<<ID_atual<<endl;
    }
}

int maior_dif_tempo_chegada(Vertice* atual, unsigned int* tempos_amigos, unsigned int* tempos_atleta){
    if(atual == nullptr){
        return 0;
    }
    cout<<"Chegou ao vertice "<<atual->get_id()<<endl;
    int retorno = maior_dif_tempo_chegada(atual->get_pai(), tempos_amigos, tempos_atleta);
    if(retorno < ((int)tempos_atleta[(atual->get_id()-1)] - (2*(int)tempos_amigos[(atual->get_id()-1)]))){
        //Encontrei uma nova maior diferenca entre o tempo de chegada do atleta e o primeiro de seus amigos
        retorno = ((int)tempos_atleta[(atual->get_id()-1)] - (2*(int)tempos_amigos[(atual->get_id()-1)]));
    }
    return retorno;
}

int Vertice::num_vertices = 0;

int main(){
    int total_vertices = -1, total_corredores = -1, total_amigos = -1;
    scanf("%i %i %i", &total_vertices, &total_corredores, &total_amigos);

    Vertice* vertices = new Vertice[total_vertices];

    for(int i=0; i<total_corredores; i++){
        int id_1=-1, id_2=-1;
        unsigned int dist = 999999999;
        scanf("%i %i %u", &id_1, &id_2, &dist);
        vertices[id_1-1].add_vizinho(&(vertices[id_2-1]), dist);
        vertices[id_2-1].add_vizinho(&(vertices[id_1-1]), dist);
    }

    Vertice** amigos = new Vertice*[total_amigos];

    for(int i=0; i<total_amigos; i++){
        int id_amigo = -1;
        cin>>id_amigo;
        amigos[i] = &(vertices[id_amigo-1]);
    }
    //Valores todos lidos
    DFS_init(vertices);


    min_heap heap(total_vertices);
    unsigned int distancias_finais_amigos[total_vertices];
    for(int i=0; i<total_vertices; i++){
        distancias_finais_amigos[i] = ((((unsigned int)(2e31))-1)<<1)+1;
    }

    Dijkstra_espalhado(heap, distancias_finais_amigos, vertices, total_vertices, amigos, total_amigos);

    heap.print_heap();
    cout<<endl<<endl<<endl<<"===================================================="<<endl<<endl<<endl;

    for(int i=0; i<total_vertices; i++){
        cout<<"("<<i+1<<","<<distancias_finais_amigos[i]<<")"<<" | ";
    }
    cout<<endl;

    DFS_init(vertices);

    unsigned int distancias_finais_atleta[total_vertices];
    for(int i=0; i<total_vertices; i++){
        distancias_finais_atleta[i] = ((((unsigned int)(2e31))-1)<<1)+1;
    }

    Dijkstra_espalhado(heap, distancias_finais_atleta, vertices, total_vertices, &vertices, 1);

    for(int i=0; i<total_vertices; i++){
        cout<<"("<<i+1<<","<<distancias_finais_atleta[i]<<")"<<" | ";
    }

    int maior_dif_tempo = maior_dif_tempo_chegada(&(vertices[total_vertices-1]), distancias_finais_amigos, distancias_finais_atleta);
    printf("%i", maior_dif_tempo);
    return 0;
}