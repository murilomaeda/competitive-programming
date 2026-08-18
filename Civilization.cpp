#include<bits/stdc++.h>
using namespace std;
const int MAXN = 3e5 + 10;
vector<int> grafo[MAXN];
int pai[MAXN], diam[MAXN], sz[MAXN], marc[MAXN];

int find(int v)
{
    if(pai[v] == v) return v;
    return pai[v] = find(pai[v]);
}

void un(int a, int b)
{
    a = find(a);
    b = find(b);

    if(a == b) return;
    if(sz[a] < sz[b]) swap(a,b);

    pai[b] = a;
    sz[a] += sz[b];

    int op1 = (diam[a] + 1)/2 + (diam[b] + 1)/2 + 1;

    diam[a] = max(max(diam[a],diam[b]),op1);
}

pair<int,int> dfs(int v, int p)
{
    pair<int,int> mprof = {v,0};
    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        pair<int,int> cur = dfs(viz,v);
        if(cur.second + 1 > mprof.second)
        {
            cur.second++;
            mprof = cur;
        }
    }
    return mprof;
}

int N,M,Q;

void diamComp(int v)
{
    marc[v] = 1;
    int ini = dfs(v,v).first;
    diam[v] = dfs(ini,ini).second;
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> N >> M >> Q;

    for(int i = 1; i <= N; i++)
    {
        diam[i] = 0;
        sz[i] = 1;
        pai[i] = i;
    }

    for(int i = 1; i <= M; i++)
    {
        int a,b; cin >> a >> b;

        un(a,b);
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    for(int i = 1; i <= N; i++)
    {
        int cur = find(i);

        if(marc[cur] != 1)
        {
            diamComp(cur);
        }
    }

    while(Q--)
    {
        int type; cin >> type;

        if(type == 1)
        {
            int a; cin >> a;
            a = find(a);
            cout << diam[a] << "\n";
        }
        else
        {
            int a,b; cin >> a >> b;


            a = find(a);
            b = find(b);

            // cout << a << " " << diam[a] << " " << b << " " << diam[b] << "\n";
            un(a,b);
        }
    }
}
