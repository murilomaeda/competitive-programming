#include<bits/stdc++.h>
#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("avx2")
using namespace std;
const int MAXN = 5e4 + 10;

pair<int,int> interval[MAXN];
int marc[MAXN];
vector<int> grafo[MAXN],id[MAXN];
int v[MAXN];
multiset<int> aux;

void query(int cur, int ini, int t)
{
    aux.insert(v[cur]);
    marc[cur] = 1;

    for(int i = 0; i < grafo[cur].size(); i++)
    {
        int viz = grafo[cur][i];
        int aresta = id[cur][i];

        if(marc[viz] == 1 || interval[aresta].first > t || interval[aresta].second <= t) continue;

        query(viz,ini,t);
    }
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,M,K; cin >> N >> M >> K;

    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];

        grafo[i].reserve(N);

        id[i].reserve(N);
    }

    for(int i = 1; i <= M; i++)
    {
        int a,b,l,r; cin >> a >> b >> l >> r;

        grafo[a].push_back(b);
        grafo[b].push_back(a);

        id[a].push_back(i);
        id[b].push_back(i);

        interval[i] = {l,r};
    }


    int Q; cin >> Q;

    while(Q--)
    {
        int ini,t; cin >> ini >> t;

        query(ini,ini,t);
        // cerr << "bonga \n";

        int resp = 0;
        int cnt = K;

        while(cnt--)
        {
            if(aux.empty()) break;
            resp += *(--aux.end());
            aux.erase(--aux.end());
        }
        aux.clear();

        for(int i = 1; i <= N; i++)
            marc[i] = 0;

        cout << resp << "\n";
    }
}
