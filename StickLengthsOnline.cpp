#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
#define int long long
using namespace std;

struct Mediana
{
    int mediana;
    multiset<int> esq, dir;
    int sumEsq, sumDir;

    Mediana(int mediana = -1, int sumEsq = 0, int sumDir = 0) : mediana(mediana), sumEsq(sumEsq), sumDir(sumDir) {}

    void balanceia()
    {
        if(dir.size() > esq.size())
        {
            int aux = *dir.begin();
            dir.erase(dir.begin());
            sumDir -= aux;
            esq.insert(aux);
            sumEsq += aux;
        }
        else if(esq.size() > dir.size() + 1)
        {
            int maiorEsq = *(--esq.end());
            esq.erase(--esq.end());
            sumEsq -= maiorEsq;
            dir.insert(maiorEsq);
            sumDir += maiorEsq;
        }
    }

    void insere(int x)
    {
        int maiorEsq = INF;
        if(!esq.empty())
            maiorEsq = *(--esq.end());

        if(x > maiorEsq)
        {
            dir.insert(x);
            sumDir += x;
        }
        else
        {
            esq.insert(x);
            sumEsq += x;
        }

        balanceia();

        mediana = *(--esq.end());
    }

    void remove(int x)
    {
        int tam = esq.size() + dir.size();
        if(esq.find(x) != esq.end())
        {
            esq.erase(esq.find(x));
            sumEsq -= x;

            balanceia();
        }
        else if(dir.find(x) != dir.end())
        {
            dir.erase(dir.find(x));
            sumDir -= x;

            balanceia();
        }
        else
        {
            cout << "1 ERRO";
        }

        if(esq.empty())
            mediana = -1;
        else
            mediana = *(--esq.end());
    }

    int getResp()
    {

        int resp = 0;
        resp += mediana*(esq.size());
        resp -= sumEsq;

        resp -= mediana*(dir.size());
        resp += sumDir;

        if(esq.empty())
            resp = -1;

        return resp;
    }
};
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,Q; cin >> N >> Q;

    if(Q != 0)
        cout << "69\n";

    Mediana bonga;


    for(int i = 1; i <= N; i++)
    {
        int x; cin >> x;
        bonga.insere(x);
    }

    cout << bonga.getResp() << "\n";

    for(int i = 1; i <= Q; i++)
    {
        int type; cin >> type;

        if(type == 0)
        {
            int x; cin >> x;

            bonga.insere(x);
            cout << bonga.getResp() << "\n";
        }
        else
        {
            int x; cin >> x;
            bonga.remove(x);
            cout << bonga.getResp() << "\n";
        }
    }
}
