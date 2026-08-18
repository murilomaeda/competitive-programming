#include<bits/stdc++.h>
#define int long long
#define ff first
#define ss second
using namespace std;
const int MAXN = 1e5 + 10;

int pai[MAXN], sz[MAXN];
vector<pair<int,pair<int,int>>> edges;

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
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n,m; cin >> n >> m;

    for(int i = 1; i <= n; i++)
    {
        sz[i] = 1;
        pai[i] = i;
    }

    for(int i = 0; i < m; i++)
    {
        int a,b,w; cin >> a >> b >> w;

        edges.push_back({w,{a,b}});
    }

    sort(edges.begin(),edges.end());

    int cost = 0;

    for(int i = 0; i < m; i++)
    {
        auto cur = edges[i];

        if(find(cur.ss.ff) == find(cur.ss.ss)) continue;

        cost += cur.ff;

        un(cur.ss.ff, cur.ss.ss);
    }

    int norm = find(1);
    for(int i = 1; i <= n; i++)
    {
        if(find(i) != norm)
        {
            cout << "IMPOSSIBLE";
            return 0;
        }
    }

    cout << cost;
}
