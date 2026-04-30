/* Membros do Grupo
 
 * Leticia Mendes
 * Pedro Gabriel F da Costa
 * Gabriel Soares Porto Campos
 * 
 * Tema: Maiores atletas do Mr Olympia
 */
  
#include <iostream>
#include <string>
#include <fstream>
#include <thread>

using namespace std;

struct atleta{
	int identificador;
	string nome;
	int titulos;
	float peso;
	string descricao;
};

//                 Efeito de texto                                  //
void typeEffect(string text, int delay=5) {
    for (char c : text) {
        cout << c << flush;
        this_thread::sleep_for(chrono::milliseconds(delay));
    }
}

//                   Confere letra minúscula                        //
string confere(){
	
	string nome;
	//Inserir nome do atleta
	typeEffect("Insira o nome do atleta: ");
	getline(cin, nome);
	cout<<endl;
	
	int aux = nome.size();
	
	//Confere se todos os digitos sao letras
	for (int i=0; i<aux; i++){
		if(nome[i] < 'A' and nome[i] < 'Z'){
			if(nome[i] < 'a' and nome[i] < 'z'){
				system("clear");
				typeEffect("Nome inválido!!!");
				cout<<endl<<endl;
				return confere();
			}	
		}
	}
		
	//Se a primeira letra for minuscula, converte para letra maiuscula 
	if (nome[0] > 'Z'){
		nome[0] = nome[0]-32;
	}
		return nome;
}

//			  Verifica se o comando é um numero decimal             //
//        Funçao criada apenas para inserir o peso do atleta        //      
float inserirfloat(string comando){
	
	string numero;
	
	typeEffect("Insira "); typeEffect(comando); typeEffect(": ");
	
	//Inserir peso
	cin >> numero;
	cout << endl;
	int aux = numero.size();
	
	//Caso o digito tenha mais de 10 casas ele é considerado invalido
	if(aux > 10){
		cout<<"Comando fora da realidade!!!"<<endl<<endl;
		return inserirfloat(comando);
	}
		
		int cont=0;
		
	//Conferindo se o numero tem apenas um ponto e se esta entre 0 e 9
	for (int i=0; i<aux; i++){
		if (numero[i] == '.'){
			i++;
			cont++;
		}
		
		if(numero[i] < '0' or numero[i] > '9' or cont > 1){
			
			cout << "Comando inválido!!!" << endl << endl;
				return inserirfloat(comando);
		}
	}
	
	//Se atender os requisitos é convertido para float e retornado
	float n = stof(numero);
	return n;
}

//             Verifica se o comando é um numero inteiro           //
int inserir(string comando){
	
	string numero;
	
		typeEffect("Insira "); typeEffect(comando); typeEffect(": ");
		
	//Inserir o comando/opcao/criterio/posicao/titulos/posiçao
	cin >> numero;
	cout << endl;
	int aux = numero.size();
	
	//Caso o digito tenha mais de 10 casas ele é considerado invalido
	if(aux > 10){
		cout<<"Comando fora da realidade!!!"<<endl<<endl;
		return inserir(comando);
	}
		
	//Confere se cada digito é um numero	
	for (int i=0; i<aux; i++){
		//Se nao está entre 0 e 9 não é um numero
		if(numero[i] < '0' or numero[i] > '9'){	
			cout << "Comando inválido!!!" << endl << endl;
				return inserir(comando);
		}
	}
	
	//converte a string numero para um inteiro e o retorna
	int n = stoi(numero);
	return n;
}

//                Salvar alterações no arquivo                     //
void salvar(atleta vet[], int t){
	char as = '"';
	ofstream saida("projeto.csv");
	
	//Salva primeiro os identificadores 
	saida << "identificador;"<<as<<"nome"<<as<<";quantidadedetitulos;peso;"<<as<<"pequenadescrição"<<as<<endl<<endl;
	
	//Depois salva as informações de cada elemento do vetor
	for (int i=0; i<t; i++){
		saida << vet[i].identificador<<";";
		saida <<as<< vet[i].nome<<as<<";";
		saida << vet[i].titulos<<";";
		saida << vet[i].peso<<";";
		saida <<as<<vet[i].descricao<<as<<";"<<endl;
	}
	saida.close();
}

//          Realocar vetor caso atinja a capacidade maxima         //
void realocar(atleta* &vet,int& capacidade){
	
	atleta *novo = new atleta[capacidade + 5];
	
	for (int i=0; i < capacidade; i++){
		novo[i] = vet[i];
	}
	delete[] vet;
	vet = novo;
	capacidade += 5;
}

//                Ordenar por titulos                              //  

void ordenarTitulos(atleta vet[], int t) {
    int maior, comando;
    typeEffect("(1) Ordenar de forma crescente");
    cout << endl;
    typeEffect("(2) Ordenar de forma decrescente");
    cout << endl;
    comando = inserir("Comando");
    cout << endl;
    system("clear");
    
    //Comando 1
		//Ordem crescente
    if(comando == 1){
		atleta aux;
		for (int i = 0; i < t - 1; i++) {
			maior = i;
			for (int j = i + 1; j < t; j++) {
				if (vet[j].titulos < vet[maior].titulos) {
					maior = j;
				}
			}
			aux = vet[i];
			vet[i] = vet[maior];
			vet[maior] = aux;
		}
    }
    
    //Comando 2
		//Ordem decrescente
    else if(comando == 2){
		atleta aux;
		for (int i = 0; i < t - 1; i++) {
			maior = i;
			for (int j = i + 1; j < t; j++) {
				if (vet[j].titulos > vet[maior].titulos) {
					maior = j;
				}
			}
			aux = vet[i];
			vet[i] = vet[maior];
			vet[maior] = aux;
		}
    }
    
    //Comando invalido
    else{
        typeEffect("Comando inválido!!!");cout << endl << endl;;
        return ordenarTitulos(vet, t);
	}
}

//                Ordenar por peso                                 //
void ordenarPeso(atleta vet[], int t) {
    int maior, comando;
    typeEffect("(1) Ordenar de forma crescente");
    cout << endl;
    typeEffect("(2) Ordenar de forma decrescente");
    cout << endl;
    comando = inserir("Comando");
    cout << endl;
    system("clear");
    
    //Comando 1
		//Ordem crescente
    if(comando == 1){
		atleta aux;
		for (int i = 0; i < t - 1; i++) {
			maior = i;
			for (int j = i + 1; j < t; j++) {
				if (vet[j].peso < vet[maior].peso) {
					maior = j;
				}
			}
			aux = vet[i];
			vet[i] = vet[maior];
			vet[maior] = aux;
		} 
    }
    
    //Comando 2
		//Ordem decrescente
    else if(comando == 2){
		atleta aux;
		for (int i = 0; i < t - 1; i++) {
			maior = i;
			for (int j = i + 1; j < t; j++) {
				if (vet[j].peso > vet[maior].peso) {
					maior = j;
				}
			}
			aux = vet[i];
			vet[i] = vet[maior];
			vet[maior] = aux;
		} 
    }
    
    //Comando invalido
    else{
        typeEffect("Comando inválido!!!");cout << endl << endl;;
        return ordenarPeso(vet, t);
	}
}
//                Ordenar por nome                                 //
void ordenarNome(atleta vet[], int t){
    int menor, comando;
    typeEffect("(1) Ordenar de forma crescente");
    cout << endl;
    typeEffect("(2) Ordenar de forma decrescente");
    cout << endl;
    comando = inserir("Comando");
    cout << endl;
    system("clear");
    
    //Comando 1 
		//Ordem crescente
    if (comando == 1){
		atleta aux;
		for (int i = 0; i < t - 1; i++) {
			menor = i;
			for (int j = i + 1; j < t; j++) {
				if (vet[j].nome < vet[menor].nome) {
					menor = j;
				}
			}
			aux = vet[i];
			vet[i] = vet[menor];
			vet[menor] = aux;
		}
    }
    
    //Comando 2
		//Ordem decrescente
    else if (comando == 2){
		atleta aux;
		for (int i = 0; i < t - 1; i++) {
			menor = i;
			for (int j = i + 1; j < t; j++) {
				if (vet[j].nome > vet[menor].nome) {
					menor = j;
				}
			}
			aux = vet[i];
			vet[i] = vet[menor];
			vet[menor] = aux;
		}
    }
    
    //Comando invalido
    else{
        typeEffect("Comando inválido!!!");cout << endl << endl;;
        return ordenarNome(vet, t);
	}
}
//                Ordenar por identificador                        //
void ordenarIdentificador(atleta vet[], int t){
	int menor, comando;
	
	typeEffect("(1) Ordenar de forma crescente");
    cout << endl;
    typeEffect("(2) Ordenar de forma decrescente");
    cout << endl;
    comando = inserir("Comando");
    cout << endl;
    system("clear");
    
    //Comando 1
		//Ordem crescente
    if (comando == 1){
		atleta aux;
		for (int i=0; i<t-1; i++){
			menor = i;
			for (int j = i+1; j<t; j++){
				if (vet[j].identificador < vet[menor].identificador)
					menor = j;
			}
			
			aux = vet[i];
			vet[i] = vet[menor];
			vet[menor] = aux;
		}
    }
    
    //Comando 2
		//Ordem descrescente
    else if (comando == 2){
		atleta aux;
		for (int i=0; i<t-1; i++){
			menor = i;
			for (int j = i+1; j<t; j++){
				if (vet[j].identificador > vet[menor].identificador)
				menor = j;
			}
			aux = vet[i];
			vet[i] = vet[menor];
			vet[menor] = aux;
		}
    }
    
    //Comando invalido
    else{
        typeEffect("Comando inválido!!!");cout << endl << endl;;
        return ordenarIdentificador(vet, t);
	}
}
/*            Ordenar vetor após adicionar ou excluir
                  
                       Selection Sort                              */
void ordenar(atleta vet[], int t, int np){
	
	int menor;
	atleta aux;
	for (int i=np-1; i<t-1; i++){
		menor = i;
		for (int j = i+1; j<t; j++){
			if (vet[j].identificador < vet[menor].identificador)
				menor = j;
			}
		aux = vet[i];
		vet[i] = vet[menor];
		vet[menor] = aux;
	}

}

//			     Adicionar novo atleta 							   //
void novoAtleta(atleta vet[],int& t, int& c){
	
	if (t >= c)
			realocar(vet, c);
			
	typeEffect("Posições disponíveis: 1 a ");cout<<c<<endl;
	
	//Inserir posição do novo atleta		
	vet[t].identificador = inserir("posição do novo atleta");
	cin.ignore();
	int novaPosicao = vet[t].identificador;
	
	if (vet[t].identificador < 0 or vet[t].identificador > c) {
        typeEffect("ERRO: Posição inválida.");cout << endl;
        return; 
    }
    
	//Inserir nome do novo atleta por função	 
	vet[t].nome = confere();
	cout<<endl;
	
	//Inserir titulos do novo atleta
	vet[t].titulos = inserir("quantidade de titulos do atleta");
	
	//Inserir peso do novo atleta
	vet[t].peso = inserirfloat("peso do atleta");
	
	//Inserir descrição do novo atleta
	typeEffect("Inserir descrição do atleta: ");
	cin.ignore();
	getline(cin, vet[t].descricao);
	cout<<endl;
	t++;
	
	//Atualizando a posição dos atletas posteriores ao novo
	for (int i=novaPosicao-1; i<t-1; i++){
		vet[i].identificador++;
	}
	
	//Ordenando o vetor para que o novo atleta esteja na posição correta
		if (novaPosicao != t+1)
	ordenar(vet, t, novaPosicao);
	
	system("clear");
	typeEffect("Novo atleta adicionado!!!");
	cout<<endl;
}

//                Remover atleta                                   //
void remover(atleta vet[], int &t) {
	
    int opcao;
	typeEffect("(1) Remover por nome");cout << endl;
	typeEffect("(2) Remover por posição");cout << endl<<endl;
	
	//Inserir opção de remoção
	opcao = inserir("o comando");
	cin.ignore();
	
	int indice = -1;
	system("clear");
	
	//Opção 1
		//Remover por nome
	if (opcao == 1){
	
		string nome = confere();
		
		//Buscando o nome e retornando o indice
		for (int i = 0; i < t; i++){
			if ((vet[i].identificador != -1) and ((vet[i].nome == nome) or nome == vet[i].nome.substr(0, nome.size()))){
				indice = i;
			}
		}
		if (indice == -1){
			typeEffect("Atleta não encontrado!!!");cout << endl;
			return;
		}
	}
	
	//Opção 2
		//Remover por posição
	else if (opcao == 2){
		int ident;
		cout<<endl;
		ident = inserir("posição");
		
		//Buscando a posição e retornando o indice
		for (int i = 0; i < t; i++){
			if ((vet[i].identificador != -1) and (vet[i].identificador == ident)){
				indice = i;
			}
		}
			if (indice == -1){
			typeEffect("Atleta não encontrado!!!");cout << endl;
			return;
		}
	}
	
	//Opção inválida
	else{
		system("clear");
		typeEffect("Opção invalida!!");cout << endl<<endl;
		return remover(vet, t);
	}
	
	//Se for valido, substitui o atleta removido pelo proximo, e o proximo pelo proximo até o fim do vetor 
	for (int i = indice; i < t - 1; i++) {
        vet[i] = vet[i + 1];
    }
	
	t--;
	
	for (int i = 0; i < t; i++) {
        vet[i].identificador = i + 1;
    }
    system("clear");
    typeEffect("Remoção concluída!!!");cout<<endl;
}

//                Imprimir catálogo                                //
void imprimirCatalogo(atleta vet[], int t){
    int comando, criterio;
    typeEffect("(1) Ordenar catálogo por posição");
    cout << endl;
    typeEffect("(2) Ordenar catálogo por quantidade de títulos");
    cout << endl;
    typeEffect("(3) Ordenar catálogo por peso");
    cout << endl;
    typeEffect("(4) Ordenar catálogo por nome");
    cout << endl<<endl;
    comando = inserir("comando de ordenação");
    cout << endl;
    system("clear");
    
	//Comando 1   
    if (comando == 1){
		ordenarIdentificador(vet, t); 
		typeEffect("(1) Imprimir catálogo todo");
		cout << endl;
		typeEffect("(2) Imprimir parte do catálogo");
		cout << endl;
		criterio = inserir("comando");
		cout << endl;
		system("clear");
		
		//Criterio 1
		if (criterio == 1){
			cout << "\n===== CATÁLOGO DE ATLETAS =====\n\n";
			
			for (int i = 0; i < t; i++) {
				cout << "────────────────────────────────────────────\n";
				cout << "🏋️  ATLETA " << vet[i].identificador << "\n";
				cout << "Nome: " << vet[i].nome << "\n";
				cout << "Títulos: " << vet[i].titulos << "\n";
				cout << "Peso: " << vet[i].peso << " kg\n";
				cout << "Descrição: " << vet[i].descricao << "\n";
				cout << "────────────────────────────────────────────\n\n";
			}
		}
		
		//Criterio 2
        else if (criterio == 2){
			int p1, p2;
			cout << "De posição 1 a posição " << t << endl;
			p1 = inserir("posição inicial");
			p2 = inserir("posição final");
			cout << endl;
			system("clear");
			
			if (p1 > p2) {
				system("clear");
				cout << "Impressão inválida!!!" << endl << endl;
				return imprimirCatalogo(vet, t);
			}
			for (int i = p1 - 1; i < p2; i++) {
				cout << "────────────────────────────────────────────\n";
				cout << "🏋️  ATLETA " << vet[i].identificador << "\n";
				cout << "Nome: " << vet[i].nome << "\n";
				cout << "Títulos: " << vet[i].titulos << "\n";
				cout << "Peso: " << vet[i].peso << " kg\n";
				cout << "Descrição: " << vet[i].descricao << "\n";
				cout << "────────────────────────────────────────────\n\n";
			}
		}
		
		//Criterio invalido
        else{
			typeEffect("Comando inválido!!!");cout << endl << endl;;
			return imprimirCatalogo(vet, t);
		}
		
     }
     
	//Comando 2
	else if (comando == 2){
		ordenarTitulos(vet, t);
		typeEffect("(1) Imprimir catálogo todo");
		cout << endl;
		typeEffect("(2) Imprimir parte do catálogo");
		cout << endl;
		criterio = inserir("comando");
		cout << endl;
		system("clear");
			
		//Criterio 1
		if (criterio == 1){
			cout << "\n===== CATÁLOGO DE ATLETAS =====\n\n";
				
			for (int i = 0; i < t; i++) {
				cout << "────────────────────────────────────────────\n";
				cout << "🏋️  ATLETA " << vet[i].identificador << "\n";
				cout << "Nome: " << vet[i].nome << "\n";
				cout << "Títulos: " << vet[i].titulos << "\n";
				cout << "Peso: " << vet[i].peso << " kg\n";
				cout << "Descrição: " << vet[i].descricao << "\n";
				cout << "────────────────────────────────────────────\n\n";
			}
		}
			
		//Criterio 2
		else if (criterio == 2){
			int p1, p2;
			cout << "De posição 1 a posição " << t << endl;
			p1 = inserir("posição inicial");
			p2 = inserir("posição final");
			cout << endl;
			system("clear");
				
			if (p1 > p2) {
				system("clear");
				cout << "Impressão inválida!!!" << endl << endl;
				return imprimirCatalogo(vet, t);
			}
				
			for (int i = p1 - 1; i < p2; i++) {
				cout << "────────────────────────────────────────────\n";
				cout << "🏋️  ATLETA " << vet[i].identificador << "\n";
				cout << "Nome: " << vet[i].nome << "\n";
				cout << "Títulos: " << vet[i].titulos << "\n";
				cout << "Peso: " << vet[i].peso << " kg\n";
				cout << "Descrição: " << vet[i].descricao << "\n";
				cout << "────────────────────────────────────────────\n\n";
			}
		}
		
		//Criterio invalido
        else{
			typeEffect("Comando inválido!!!");cout << endl << endl;;
			return imprimirCatalogo(vet, t);
		}
     }
     
	//Comando 3
	else if (comando == 3){
		ordenarPeso(vet, t);
		typeEffect("(1) Imprimir catálogo todo");
		cout << endl;
		typeEffect("(2) Imprimir parte do catálogo");
		cout << endl;
		criterio = inserir("comando");
		cout << endl;
		system("clear");
		
		//Criterio 1
		if (criterio == 1){
			cout << "\n===== CATÁLOGO DE ATLETAS =====\n\n";
			
			for (int i = 0; i < t; i++) {
				cout << "────────────────────────────────────────────\n";
				cout << "🏋️  ATLETA " << vet[i].identificador << "\n";
				cout << "Nome: " << vet[i].nome << "\n";
				cout << "Títulos: " << vet[i].titulos << "\n";
				cout << "Peso: " << vet[i].peso << " kg\n";
				cout << "Descrição: " << vet[i].descricao << "\n";
				cout << "────────────────────────────────────────────\n\n";
			}
		}
		
		//Criterio 2
		else if (criterio == 2){
			int p1, p2;
			cout << "De posição 1 a posição " << t << endl;
			p1 = inserir("posição inicial");
			p2 = inserir("posição final");
			cout << endl;
			system("clear");
				
			if (p1 > p2) {
				system("clear");
				cout << "Impressão inválida!!!" << endl << endl;
				return imprimirCatalogo(vet, t);
			}
				
			for (int i = p1 - 1; i < p2; i++) {
				cout << "────────────────────────────────────────────\n";
				cout << "🏋️  ATLETA " << vet[i].identificador << "\n";
				cout << "Nome: " << vet[i].nome << "\n";
				cout << "Títulos: " << vet[i].titulos << "\n";
				cout << "Peso: " << vet[i].peso << " kg\n";
				cout << "Descrição: " << vet[i].descricao << "\n";
				cout << "────────────────────────────────────────────\n\n";
			}
		}
			
		//Criterio invalido
		else{
			typeEffect("Comando inválido!!!");cout << endl << endl;;
			return imprimirCatalogo(vet, t);
		}
     }
     
    //Comando 4
	else if (comando == 4){
		ordenarNome(vet, t); 
		typeEffect("(1) Imprimir catálogo todo");
		cout << endl;
		typeEffect("(2) Imprimir parte do catálogo");
		cout << endl;
		criterio = inserir("comando");
		cout << endl;
		system("clear");
		
		//Criterio 1
		if (criterio == 1){
			cout << "\n===== CATÁLOGO DE ATLETAS =====\n\n";
			for (int i = 0; i < t; i++) {
				cout << "────────────────────────────────────────────\n";
				cout << "🏋️  ATLETA " << vet[i].identificador << "\n";
				cout << "Nome: " << vet[i].nome << "\n";
				cout << "Títulos: " << vet[i].titulos << "\n";
				cout << "Peso: " << vet[i].peso << " kg\n";
				cout << "Descrição: " << vet[i].descricao << "\n";
				cout << "────────────────────────────────────────────\n\n";
			}
		}
		
		//Criterio 2
        else if (criterio == 2){
			int p1, p2;
			cout << "De posição 1 a posição " << t << endl;
			p1 = inserir("posição inicial");
			p2 = inserir("posição final");
			cout << endl;
			system("clear");
			
			if (p1 > p2) {
				system("clear");
				cout << "Impressão inválida!!!" << endl << endl;
				return imprimirCatalogo(vet, t);
			}
			
			for (int i = p1 - 1; i < p2; i++) {
				cout << "────────────────────────────────────────────\n";
				cout << "🏋️  ATLETA " << vet[i].identificador << "\n";
				cout << "Nome: " << vet[i].nome << "\n";
				cout << "Títulos: " << vet[i].titulos << "\n";
				cout << "Peso: " << vet[i].peso << " kg\n";
				cout << "Descrição: " << vet[i].descricao << "\n";
				cout << "────────────────────────────────────────────\n\n";
			}
		}
		
		//Criterio invalido
		else{
			typeEffect("Comando inválido!!!");cout << endl << endl;;
			return imprimirCatalogo(vet, t);
		}
    }
      
    //Comando invalido
	else{
        typeEffect("Comando inválido!!!");cout << endl << endl;;
        return imprimirCatalogo(vet, t);
	}
	
	ordenar(vet, t, 1);
}


//                 Busca por nome                                  //
void BuscaPorNome(atleta vet[], int t){
	system("clear");

	string procurado;
	
	cin.ignore();
	//Inserir o procurado
	procurado = confere();
	cout<<endl;
	
	int aux = -1;
	
	//Busca e retorna o indice
	for (int i=0; i<t; i++){
		if (procurado == vet[i].nome or procurado == vet[i].nome.substr(0, procurado.size()))
			aux = i;		
	}
	
	if (aux == -1){
		typeEffect("Atleta não encontrado!!!");
		cout<<endl<<endl;
	}
	
	//Exibe as informaçoes do indice retornado	
	if (aux != -1) {
		system("clear");
		cout << "Atleta encontrado!!!"<<endl<<endl;
		cout << "────────────────────────────────────────────\n";
            cout << "🏋️  ATLETA " << vet[aux].identificador << "\n";
            cout << "Nome: " << vet[aux].nome << "\n";
            cout << "Títulos: " << vet[aux].titulos << "\n";
            cout << "Peso: " << vet[aux].peso << " kg\n";
            cout << "Descrição: " << vet[aux].descricao << "\n";
            cout << "────────────────────────────────────────────\n\n";
	}
	
}

//                Busca por Posição								   //
void BuscaPorPosicao(atleta vet[], int t){
	system("clear");

	int procurado, aux=-1;
	
	//Inserir posiçao procurada
	procurado = inserir("atleta procurado");
	cout << endl;
	
	//Busca e retorna o indice
	for (int i=0; i<t; i++){
		if (vet[i].identificador == procurado)
			aux = i;
	}
	
	if (aux == -1)
		typeEffect("Atleta não encontrado!!!");
	
	//Exibe as informaçoes do indice retornado	
	else{
		system("clear");
		cout << "Atleta encontrado!!!"<<endl<<endl;
		cout << "────────────────────────────────────────────\n";
        cout << "🏋️  ATLETA " << vet[aux].identificador << "\n";
        cout << "Nome: " << vet[aux].nome << "\n";
        cout << "Títulos: " << vet[aux].titulos << "\n";
        cout << "Peso: " << vet[aux].peso << " kg\n";
        cout << "Descrição: " << vet[aux].descricao << "\n";
        cout << "────────────────────────────────────────────\n\n";
	}
	
}
//				  Troca de posições 							   //
void troca(atleta vet[], int t){
	int p1, p2;
		
		typeEffect("Trocar posição de atleta");
		cout<<endl<<endl;
		typeEffect("Posições válidas: entre 0 e ");
		cout<<t<<endl<<endl;
		
		//Inserir a posiçao do primeiro atleta
		p1 = inserir("a primeira posição");
		//Confere se é valido
		while (p1 < 0 or p1 > t){
			system("clear");
			typeEffect("posição inválida");
			cout<<endl<<endl;
			typeEffect("Posições válidas: entre 0 e ");
			cout<<t<<endl<<endl;
			cout<<endl;
			p1 = inserir("posição");
		}
		
		system("clear");
			
		//Inserir a posiçao do segundo atleta
		p2 = inserir("a segunda posição");
		//Confere se é valido
		while (p2 < 0 or p2 > t){
			system("clear");
			typeEffect("posição inválida");
			cout<<endl<<endl;
			typeEffect("Posições válidas: entre 0 e ");
			cout<<t<<endl<<endl;
			cout<<endl;
			p2 = inserir("posição");
		}
		
		p1--;
		p2--;
	//guarda o identificador antes da troca para manter no mesmo indice
	int id = vet[p1].identificador;
	int id2 = vet[p2].identificador;
	
	atleta aux = vet[p2];
	//troca as informaçoes dos vetores
	vet[p2] = vet[p1];
	vet[p1] = aux;
	
	//Mantem o identificador do indice
	vet[p2].identificador = id2;
	vet[p1].identificador = id;
	system("clear");
	typeEffect("Troca concluída!!!");cout<<endl;
}

//                    Função principal                             //
int main(){
	
	int tamanho = 0;
	int capacidade = 40;
	char lixo;
	string linha;
	atleta *vet = new atleta[capacidade];
	bool enunciado = true;
	
	ifstream entrada("projeto.csv");
	
	//Erro se a entrada não receber
	if (!(entrada)){
		cout << "Erro: não foi possível abrir o arquivo";	
		enunciado = false;
	}else{
		getline(entrada,linha);
		}
		
	//Lendo as informações de cada atleta;
	if (enunciado){
		while (getline(entrada, linha)){
		
			entrada >> vet[tamanho].identificador;
			entrada >> lixo;
			entrada.ignore();
			getline(entrada, vet[tamanho].nome,'"');
			entrada >> lixo;
			entrada >> vet[tamanho].titulos;
			entrada >> lixo;
			entrada >> vet[tamanho].peso;
			entrada >> lixo;
			entrada.ignore();
			getline(entrada, vet[tamanho].descricao,'"');
			tamanho++;
		
		//Realocação do vetor caso ele atinja a capacidade máxima;
		if (tamanho == capacidade-1 )
			realocar(vet, capacidade);
		}
		tamanho--;
	}
	
	
	while (enunciado){
		
	//Imprimindo os comando da interface
	
		cout << "\033[1m\033[33m\n=== MENU MR. OLYMPIA ===\033[0m\n";
		cout << endl;
		typeEffect("(1) Busca de atleta");
		cout << endl;
		typeEffect("(2) Alteração de posição de atletas");
		cout << endl;
		typeEffect("(3) Imprmir o catálogo");
		cout << endl;  
		typeEffect("(4) Adicionar atleta");
		cout <<endl;
		typeEffect("(5) Remover atleta");
		cout << endl;
		typeEffect("(6) Salvar arquivo");
		cout << endl;
		typeEffect("\033[31m\n(7) Encerrar programa\033[0m");
		cout << endl<<endl;
		int comando;
		comando = inserir("o comando");
		cout<<endl;
	
		//Busca de atletas
		if (comando == 1){
			system("clear");
		
			bool buscardnv = true;
		
			while (buscardnv){
		
				system("clear");
				typeEffect("(1) Busca por nome");cout<<endl;
				typeEffect("(2) Busca por posição");cout<<endl<<endl;
				comando = inserir("o comando");
		
				if (comando == 1)
					BuscaPorNome(vet, tamanho);
			
				else if (comando == 2)
					BuscaPorPosicao(vet, tamanho);
				
				else{
					cout << "Comando inválido!!!"<<endl;
				}
			
				bool continuar = true;
		
				while (continuar){
					typeEffect("Buscar novo atleta?");cout<<endl;
					typeEffect("(1) Sim");cout<<endl;
					typeEffect("(2) Não");cout<<endl<<endl;
					comando = inserir("o comando");
		
					if (comando == 1){
						buscardnv = true;
						continuar = false;
						system("clear");
					}
					
					else if (comando == 2){
						buscardnv = false;
						continuar = false;
						system("clear");
					}
					
					else{
						typeEffect("Comando inválido");
						continuar = true;
						cout<<endl; 
					}
				}
			}
		}
	
		//Alteração de atletas	
		else if (comando == 2){
			system("clear");
			troca(vet, tamanho);
		}
		
		//Imprimir catalogo		
		else if (comando == 3){
			system("clear");
			imprimirCatalogo(vet, tamanho);
		}
			
		//Adicionar novo atleta
		else if (comando == 4){
			system("clear");
			novoAtleta(vet, tamanho, capacidade);
		}
		
		//Remover atleta
		else if (comando == 5){
			system("clear");
			remover(vet, tamanho);
		} 
		
		//Salvar arquivo
		else if (comando == 6){
			
		system("clear");
		typeEffect("Arquivo salvo!!!");
		cout<<endl;
		salvar (vet, tamanho);
		
		}
	
		//Encerrar programa
		else if (comando == 7){
			enunciado = false;
		}
		
		//Comando inválido
		else{
			system("clear"); 
			typeEffect("Comando inválido!!!");
			cout<<endl;
		}
	}
	
	delete[] vet;
	entrada.close();	
	return 0;
}
