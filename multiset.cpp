#include<bits/stdc++.h>
using namespace std;

int main()
{
	//Basico de ponteiros

	int id = 0;

	int v[] = {1,2,3,4};

    //a eh uma variavel que aponta pra um espaco na memoria que guarda um inteiro
    int* a = v; 

    //Vai imprimir um endereço
    cout << a << "\n";

    //Para imprimir o valor na variável a
    cout << *a << "\n";

    //Vai uma posição para frente na memória
    a++;

    cout << *a << "\n";

    //Vai uma posição para trás na memória
    a--;

    cout << *a << "\n";


    //Set
    //Conseguimos inserir elementos, que são guardados em ordem crescente e sem repeticao.
    set<int> s;

	s.insert(10);
    s.insert(1);
    s.insert(5);
    s.insert(5);
    s.insert(4);
    s.insert(10);

    cout << "Tamanho do set: " << s.size() << "||\n";

    //Como acessar o primeiro menor, segundo menor (sem tirar eles do set)
    cout << *s.begin() << " " << *(++s.begin()) << "\n"; 

    //Como acessar o maior e o segundo maior elemento (sem tirar eles do set)
    //s.end() -> aponta pra um endereço de memória depois do fim do set
    //--s.end() -> aponta pro endereço de memória do último (maior) elemento do set
    cout << *(--s.end()) << " " << *(--(--s.end())) << "\n";

    cout << *(s.upper_bound(3)) << " " << *(--s.upper_bound(3)) << "\n";

    //Para apagar elementos
    //Usando valor
    s.erase(10);
    //Usando o ponteiro para esses elementos
    s.erase(s.begin());

    //Multiset
    //Conseguimos inserir elementos, que são guardados em ordem crescente e com repeticao.
    multiset<int> ms;

	ms.insert(10);
    ms.insert(1);
    ms.insert(5);
    ms.insert(5);
    ms.insert(4);
    ms.insert(10);

    cout << "Tamanho do multiset: " << ms.size() << "||\n";

    //Como acessar o primeiro menor, segundo menor (sem tirar eles do set)
    cout << *ms.begin() << " " << *(++ms.begin()) << "\n"; 

    //Como acessar o maior e o segundo maior elemento (sem tirar eles do set)
    //s.end() -> aponta pra um endereço de memória depois do fim do set
    //--s.end() -> aponta pro endereço de memória do último (maior) elemento do set
    cout << *(--ms.end()) << " " << *(--(--ms.end())) << "\n";

    cout << *(ms.upper_bound(3)) << " " << *(--ms.upper_bound(3)) << "\n";

    //Para apagar elementos
    //Usando valor -> Cuidado! (apaga TODOS os elementos de valor 10)
    ms.erase(10);
    //Se quisermos usar valor, mas apagar só um dos elementos (ms.find(10) retorna um ponteiro pra um elemento com valor 10):
    ms.erase(ms.find(10));
    //Usando o ponteiro para esses elementos (apaga só esse elemento)
    ms.erase(ms.begin());

}