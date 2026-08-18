#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
#define int long long
using namespace std;
const int MAXN = 1e5 + 10;

int idCiclo[MAXN], paiCiclo[MAXN], pai[MAXN], sum[MAXN] ;
int inGrau[MAXN], marc[MAXN], custo[MAXN];

//guardo um multiset para guardar os pesos das arestas de um vértice
multiset<int> maior[MAXN];

int n;
//conta número de ciclos
int cont = 0;
//identifica se só tem 1 ciclo (grafo inicial = grafo final)
bool soh1 = true;
//guarda a resposta
int soma = 0;

//Chamo essa função toda vez que acho um ciclo na lenhadora
void acheiCiclo(int v)
{
    ++cont;
    int cur = v;

    //variável para identificar se em algum momento foi cortado uma aresta verde
    bool temVerde = false;
    //aqui guardo o caso de menor perda de cortar uma verde ao invés de uma vermelha
    int menDif = INF;
    //armazeno também a aresta de menor custo do ciclo
    int menCiclo = INF;

    while(!marc[cur])
    {
        marc[cur] = 1;
        idCiclo[cur] = cont;
        paiCiclo[cur] = cur;
        menCiclo = min(menCiclo, custo[cur]);

        //tiro do sum e do maior para não ser contabilizado no cálculo de resposta
        //que faço mais para frente considerando só árvore
        //já que essa aresta vai continuar
        sum[pai[cur]] -= custo[cur];
        maior[pai[cur]].erase(maior[pai[cur]].find(custo[cur]));

        //se o próximo vértice não é uma intersecção entre uma árvore e um ciclo
        //eu só continuo
        if(maior[pai[cur]].empty())
        {
            cur = pai[cur];
            continue;
        }

        //se for, eu tento ver se ele tem a menor diferença entre aresta verde e vermelha
        menDif = min(menDif, (custo[cur] - (*(--maior[pai[cur]].end()))));

        //vejo se é melhor cortar a aresta verde ou a vermelha
        if(custo[cur] <= (*--maior[pai[cur]].end()))
        {
            //corto a verde
            temVerde = true;
            soma += custo[cur];
        }
        else
        {
            //corto a vermelha
            soma += (*(--maior[pai[cur]].end()));
        }

        cur = pai[cur];
    }

    //se não teve corte verde, considero os dois casos (aresta azul e aresta verde)
    //para abrir o ciclo
    if(!temVerde)
    {
        soma += min(menCiclo, menDif);
    }
}

//lenhadora para processar o functional graph inicial
void lenhadora()
{
    vector<int> proc;
    queue<int> q;

    for(int i = 1; i <= n; i++)
    {
        if(inGrau[i]) continue;

        soh1 = false;
        q.push(i);
        marc[i] = 1;
    }

    while(!q.empty())
    {
        int cur = q.front(); q.pop();

        marc[cur] = 1;
        inGrau[pai[cur]]--;
        proc.push_back(cur);

        if(!inGrau[pai[cur]]) q.push(pai[cur]);
    }

    for(int i = 1; i <= n; i++)
        if(!marc[i]) acheiCiclo(i);

    reverse(proc.begin(), proc.end());

    for(int cur : proc)
    {
        paiCiclo[cur] = paiCiclo[pai[cur]];
    }

}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> n;

    for(int i = 1; i <= n; i++)
    {
        cin >> pai[i] >> custo[i];

        inGrau[pai[i]]++;
        sum[pai[i]] += custo[i];
        maior[pai[i]].insert(custo[i]);
    }


    lenhadora();
    //se tiver mais que um ciclo,
    if(cont > 1) soh1 = false;

    for(int i = 1; i <= n; i++)
    {
        //simplesmente tiro todas as arestas que chegam em i menos a de maior custo
        int aux;
        if(maior[i].empty()) aux = 0;
        else aux = *(--maior[i].end());
        soma += sum[i] - aux;
    }

    //se grafo inicial == grafo final, não faço nada
    if(soh1) soma = 0;

    cout << soma;
}
