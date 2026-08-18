#include<bits/stdc++.h>
using namespace std;

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    //Set - guarda objetos, de forma ordenada e sem repetição
    set<int> s;


    //Colocar e tirar elementos é O(log)
    s.insert(14);
    s.insert(10);
    s.insert(7);
    s.insert(10);

    //Só conseguimos acessar o primeiro e o último elemento
    //while(!s.empty())
    //{
    //    cout << *s.begin() << "\n";
    //    s.erase(s.begin());
    //}

    //Consegue fazer uma busca binária nele
    
    //Lower bound de x em s é o primeiro elemento >= x
    //Retorna um ponteiro
    cout << *s.lower_bound(8) << "||\n";

    //Upper bound de x em s é o primeiro elemento > x
    //Retorna um ponteiro
    cout << *s.upper_bound(7) << "\n";

    //Quando o x do Upper ou Lower Bound for maior que o maior elemento do set, a função retorna s.end()
    if(s.upper_bound(100) == s.end())
    {
        cout << "não tem\n";
    }

    //Para tirar elementos, temos que passar o ponteiro pra função erase
    s.erase(s.upper_bound(7));
    s.upper_bound({3,-1})
    s.erase(s.begin());
    //Apaga o elemento
    s.erase(8);

    //Multiset é o set, só que os elementos podem repetir
    //As operações funcional igual
    mulstiset<int> mset;

    //A única diferença importante no multiset é o .erase
    //No multiset se eu der 
    mset.erase(8);
    //Apaga TODOS os elementos 8

    //Para apagar só um elemento
    mset.erase(mset.find(8));


}