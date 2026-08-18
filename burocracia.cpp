#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;

const int MAXN = 1e5 + 10;
const int LOG = 22;
int seg[MAXN*4],marc[MAXN*4], dp[MAXN][LOG], tin[MAXN], tout[MAXN];
int N,temp = 0;
vector<int> grafo[MAXN];

//Lineariza a árvore
void setup(int v, int p)
{
    tin[v] = ++temp;
    for(int viz : grafo[v])
    {

        if(viz == p)
                continue;
        setup(viz,v);
    }
    tout[v] = temp;
}

//[ini,fim] é o intervalo representado pelo nó "pos" da seg
//queremos setar o intervalo [p,q] para ter pai igual a "val"
void update(int pos, int ini, int fim, int p, int q, int val)
{
    //se o [ini,fim] e [p,q] são disjuntos, não faz nada
    if(p > fim || q < ini) return;

    //se [ini,fim] está inteiramente contido no intervalo [p,q]
    if(p <= ini && fim <= q)
    {
        //com a observação, podemos só setar seg[pos] = val
        //não é necessário descer para os filhos de pos
        seg[pos] = min(seg[pos],val);
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    //se não está inteiramente contido, desce até achar um que esteja inteiramente contido em [p,q].
    update(e,ini,m,p,q,val);
    update(d,m+1,fim,p,q,val);
}

//o nó "pos" representa o intervalo de tin [ini,fim]
//queremos saber o pai do vértice i tal que tin[i] = id
int query(int pos, int ini, int fim, int id)
{

    //se id não está em [ini,fim], retorna que é inválido (é bom ter, mesmo que isso nunca aconteça)
    if(id > fim || id < ini) return -1;

    //se for diferente de INF, todos os filhos tem o mesmo pai (seg[pos])
    //como id já está em [ini,fim], só retorna seg[pos]
    if(ini == fim || seg[pos] != INF)
        return seg[pos];

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    //se o id que estamos buscando está na esquerda, retorna o da esquerda
    //caso contrário retorna o da direita
    if(id <= m) return query(e,ini,m,id);
    else return query(d,m+1,fim,id);
}

//Responde quem está k posições acima do vértice v
int responde(int v, int k)
{
    //acha o pai de v
    int paiCur = query(1,1,N,tin[v]);

    //Faz o binary lifting para ver quem está k - 1 posições acima do pai de v
    k--;
    for(int i = 0; i < LOG; i++)
    {
        if(k & (1 << i))
        {
            paiCur = dp[paiCur][i];
        }
    }
    return paiCur;
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

   cin >> N;

   //Lê o grafo e inicializa a dp do binary lifting
    dp[1][0] = 1;
    for(int i = 2; i <= N; i++)
    {
        cin >> dp[i][0];
        grafo[dp[i][0]].push_back(i);
    }

    setup(1,1);

    //Calcula a dp do binary lifting
    for(int i = 1; i < LOG; i++)
    {
        for(int j = 1; j <= N; j++)
        {
            dp[j][i] = dp[dp[j][i-1]][i-1];
        }
    }


    //Inicializa todo nó da seg como INF
    for(int i = 1; i <= 4*N; i++)
    {
        seg[i] = INF;
    }

    //Inicializa as folhas da seg como os os pais dos vértices na árvore inicial
    for(int i = 1; i <= N; i++)
    {
        update(1,1,N,tin[i],tin[i],dp[i][0]);
    }

    int Q; cin >> Q;

    while(Q--)
    {

        int type; cin >> type;

        if(type == 1)
        {
            int v,k; cin >>  v >> k;

            cout << responde(v,k) << "\n";
        }
        else
        {
            int v; cin >> v;
            //Veja que o update é de tin[v] + 1 até tout[v] e não de tin[v] até tout[v]
            //Isso porque não podemos setar que o pai de v é o próprio v
            update(1,1,N,tin[v] + 1,tout[v],v);
        }
    }

}
