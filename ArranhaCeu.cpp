#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;
int v[MAXN], seg[MAXN*4];

void build(int pos, int ini, int fim)
{
    if(ini == fim)
    {
        seg[pos] = v[ini];
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    build(e,ini,m);
    build(d,m+1,fim);

    seg[pos] = seg[e] + seg[d];
}

void update(int pos, int ini, int fim, int id, int val)
{
    if(id < ini || id > fim) return;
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
    if(q < ini || p > fim) return 0;

    if(p <= ini && fim <= q) return seg[pos];

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,q; cin >> n >> q;

    for(int i = 1; i <= n; i++) cin >> v[i];

    build(1,1,n);

    for(int i = 0; i < q; i++)
    {
        int type; cin >> type;
        if(type == 0)
        {
            int k,p; cin >> k >> p;
            update(1,1,n,k,p);
        }
        else
        {
            int k; cin >> k;
            cout << query(1,1,n,1,k) << "\n";
        }
    }
}
