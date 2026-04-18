#include <iostream>
#include <fstream>

using namespace std;

int main(){
	string nome_arquivo;

	ifstream arquivo_out("/home/enzo/Desktop/output.txt");
	if(!arquivo_out.is_open()){
		cout<<"Arquivo de saida nao pode ser aberto."<<endl;
		return -1;
	}
	cin>>nome_arquivo;
	ifstream arquivo_gabarito(nome_arquivo);
	if(!arquivo_gabarito.is_open()){
		cout<<"Arquivo gabarito nao pode ser aberto."<<endl;
		return -1;
	}

	string str_o, str_g;
	int palavra = 0;

	while(arquivo_out>>str_o && arquivo_gabarito>>str_g){
		palavra++;
		if(str_o != str_g){
			cout<<"Arquivos diferem nos seguintes termos:"<<endl;
			cout<<"Palavra: "<<palavra<<endl;
			cout<<"Out:   "<<str_o<<endl;
			cout<<"Gab:   "<<str_g<<endl;
			return 0;
		}
	}
	cout<<"Arquivos sao identicos."<<endl;

	return 0;
}