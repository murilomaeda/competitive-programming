#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 2e5 + 10;

vector<int> grafo[MAXN];
int tin[MAXN],pai[MAXN],chain[MAXN],val[MAXN];
int sub[MAXN];
int seg[MAXN*4];
int N,Q;


void update(int pos, int ini, int fim, int id, int val)
{
    if(id > fim || id < ini) return;

    if(ini == fim)
    {
        seg[pos] = val;
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    update(e,ini,m,id,val);
    update(d,m+1,fim,id,val);

    seg[pos] = seg[e] + seg[d];
}

int query(int pos, int ini, int fim, int p, int q)
{
    if(p > fim || q < ini) return 0;

    if(p <= ini && fim <= q)
        return seg[pos];

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}

int temp = 0;
void dfsInit(int v, int p)
{
    sub[v] = 1;
    pai[v] = p;


    for(int i = 0; i < grafo[v].size(); i++)
    {
        int viz = grafo[v][i];
        if(viz == p) continue;

        dfsInit(viz,v);
        sub[v] += sub[viz];

        if(grafo[v][0] == p || sub[viz] > sub[grafo[v][0]])
            swap(grafo[v][i],grafo[v][0]);
    }
}

void Decompose(int v, int p)
{
    // cerr << temp << "||\n";
    // cerr << v << " " << p << "||\n";
    tin[v] = ++temp;
    if(v == grafo[p][0])
        chain[v] = chain[p];
    else
        chain[v] = v;

    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        Decompose(viz,v);
    }
}

void updateHLD(int v, int val)
{
    update(1,1,N,tin[v],val);
}

int queryHLD(int v)
{
    int u = v;
    int resp = 0;
    while(1)
    {
        // cerr << u << "||\n";
        // cerr << chain[u] << " " << u << " " << query(1,1,N,tin[chain[u]],tin[u]) <<  "||\n";
        resp += query(1,1,N,tin[chain[u]],tin[u]);

        if(chain[u] == 1) break;

        u = pai[chain[u]];
    }

    return resp;
}


int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> N >> Q;

    for(int i = 1; i <= N; i++)
        cin >> val[i];

    for(int i = 1; i < N; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    dfsInit(1,1);
    Decompose(1,1);

    for(int i = 1; i <= N; i++)
    {
        // cerr << tin[i] << " ";
        update(1,1,N,tin[i],val[i]);
    }
    // cerr << "\n";

    while(Q--)
    {
        int type; cin >> type;

        if(type == 1)
        {
            int vert,x; cin >> vert >> x;
            updateHLD(vert,x);
        }
        else
        {
            int s; cin >> s;

            cout << queryHLD(s) << "\n";
        }
    }
}
