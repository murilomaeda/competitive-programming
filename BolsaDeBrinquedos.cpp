#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 1e6 + 10;
int seg[MAXN*4], v[MAXN], preco[MAXN];
int n,m,k;

void build(int pos, int ini, int fim)
{
    if(ini == fim)
    {
        seg[pos] = preco[v[ini]];
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    build(e,ini,m);
    build(d,m+1,fim);

    seg[pos] = min(seg[e],seg[d]);
}

int query(int pos, int ini, int fim, int p, int q)
{
    if(p > fim || q < ini) return INF;

    if(p <= ini && fim <= q) return seg[pos];

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    return min(query(e,ini,m,p,q), query(d,m+1,fim,p,q));
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    cin >> n >> m >> k;

    for(int i = 1; i <= m; i++)
    {
        cin >> preco[i];
    }

    for(int i = 1; i <= n; i++)
    {
        cin >> v[i];
    }

    build(1,1,n);

    int q; cin >> q;
    while(q--)
    {
        int l,r; cin >> l >> r;
        cout << query(1,1,n,l,r) << "\n";
    }
}
