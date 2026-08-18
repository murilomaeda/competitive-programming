#include<bits/stdc++.h>
using namespace std;

int main()
{
	cin.tie(0)->sync_with_stdio(0);

	//É um array com tamanho dinânmico
	vector<int> v;

	//Pra colocar elementos vector:
	v.push_back(5);
	v.push_back(4);
	v.push_back(3);
	v.push_back(1);

	//Inicialmente o tamanho é zero, e agora é 4
	for(int i = 0; i < v.size(); i++)
	{
		//Para acessar as posições é só fazer igual num vetor
		cout << v[i] << "\n";
	}

	//Podemos também tirar elementos em O(1), mas só o último elemento
	v.pop_back(); 

	//Podemos tirar elementos no meio do vector, mas isso custa O(qtd de elementos na direita);
	v.erase(2); //Apaga só o elemento no índice 2 (v[2])

	//Para ordernar
	sort(v.begin(),v.end());

//---------------------------------------------------------------------------------------------

	//Funcina igual uma fila na vida real (FIFO - First In First Out)
	//O primeiro cara que entra na fila, é o primeiro cara que sai
	queue<int> q;

	//Pra colocar um elemento na queue
	q.push(5);
	q.push(4);
	q.push(0);
	q.push(7);

	//Para percorrer (não podemos acessar um elemento qualquer, só o primeiro)
	while(!q.empty())
	{
		//Pra acessar o primeiro elemento
		cout << q.front() << "\n";

		//Pra tirar um elemento
		q.pop();
	}

//---------------------------------------------------------------------------------------------
	//Funciona igual uma pilha na vida real (FILO - First In Last Out)
	
	stack<int> s;

	//Pra colocar um elemento na stack
	s.push(5);
	s.push(4);
	s.push(0);
	s.push(7);

	//Para percorrer (não podemos acessar um elemento qualquer, só o primeiro)
	while(!s.empty())
	{
		//Pra acessar o primeiro elemento
		cout << s.top() << "\n";

		//Pra tirar um elemento
		s.pop();
	}
//---------------------------------------------------------------------------------------------
	//Map é como se fosse um vetor que conseguimos colocar qualquer coisa na parte do endereço
	//Map vai ser vários pares únicos de [chave,valor]
	//map<tipo da chave, tipo do valor> NomeDoMap
	//map[chave] = valor

	//Operações no map tem custo O(log N), N é a quantidade de pares [chave,valor];

	map<string,int> m;
	//Checa se já definimos algum valor pra uma certa chave
	if(m.find("chave") == m.end()) cout << "Não definimos ainda";
	//Acessar uma casa no map eh O(log N), N eh quantos elementos tem no map

	//Podemos iterar por todos os pares [chave,valor] de um map:
	for(auto [chave,valor] : m)
	{
		cout << chave << " " << valor << "||\n";
	} 

	for(pair<string,int> atual : m)
	{
		cout << atual.first << " " << atual.second << "||\n";
	} 

//---------------------------------------------------------------------------------------------
	//Set guarda varios elementos, em ordem e sem repetir
	//So conseguimos acessar o primeiro e o ultimo elemento
	//set<tipo> NomeDoSet;

	//No Set as operações tem custo O(log N)

	set<int> st;

	//Para adicionar elementos:
	st.insert(5);
	st.insert(5);
	st.insert(5);
	st.insert(10);
	st.insert(7);
	st.insert(8);

	//st.begin() -> retorna um ponteiro pro primeiro elemento do set
	//*st.begin() -> conseguimos o valor do primeiro elemento do set

	//--st.end() -> ponteiro para o ultimo elemento do set
	//*(--st.end()) -> valor do ultimo elemento do set

	//st.erase(5) -> apaga o valor 5
	//st.erase(st.begin()) -> apaga o primeiro elemento

	//st.empty() -> retorna true se ta vazio
	//st.size() -> retorna quantos elementos tem no set

	//st.find(6) -> retorna um ponteiro pro elemento de valor 6 do set, se ele existir
	//se nao existir, vai apontar para st.end()
	if(st.find(6) != st.end()) cout << "Ta dentro do set";

	//st.lower_bound(x) retorna um ponteiro pro primeiro valor do set que eh >= x 
	//st.upper_bound(x) retorna um ponteiro pro primeiro valor do set que eh > x
	//Se x for maior que todo mundo, vai apontar para st.end()

//---------------------------------------------------------------------------------------------
	//Multiset -> eh um set so que pode ter elementos repetidos

	//No Multiset as operações tem custo O(log N)

	multiset<int> multist;
	//Sintaxe para tudo vai ser igual ao set

	//PARA APAGAR ELEMENTOS
	//multist.erase(st.begin()) -> apaga so o elemento que ta nesse ponteiro
	//multist.erase(5) -> apaga TODOS os elementos 5
	//multist.erase(multist.find(5)) -> apaga so um dos 5
}