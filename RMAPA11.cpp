#include<bits/stdc++.h>
#define ff first
#define ss second
using namespace std;

const int MAXN = 5e2 + 10;
int pai[MAXN];
int sz[MAXN];
vector<pair<int,pair<int,int>>> edges;

void build(int v)
{
    sz[v] = 1;
    pai[v] = v;
}

int find(int v)
{
    if(pai[v] == v) return v;
    else return pai[v] = find(pai[v]);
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

bool cmp(pair<int,pair<int,int>> a, pair<int,pair<int,int>> b)
{
    return a.ff < b.ff;
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m; cin >> n >> m;
    for(int i = 1; i <= n; i++) build(i);
    for(int i = 0; i < m; i++)
    {
        int a,b,w; cin >> a >> b >> w;
        edges.push_back({w,{a,b}});
    }

    sort(edges.begin(),edges.end(),cmp);

    int resp = 0;
    for(auto cur: edges)
    {
        int a = cur.ss.ff;
        int b = cur.ss.ss;

        a = find(a);
        b = find(b);

        if(a == b) continue;
        else
        {
            resp += cur.ff;
            un(a,b);
        }
    }

    cout << resp;
}
