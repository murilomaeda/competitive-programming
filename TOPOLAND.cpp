#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e5 + 10;
int seg[MAXN*4], v[MAXN];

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

    seg[pos] = max(seg[e],seg[d]);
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

    seg[pos] = max(seg[e],seg[d]);
}

int query(int pos, int ini, int fim, int p, int q)
{
    if(p > fim || q < ini) return 0;
    if(p <= ini && fim <= q) return seg[pos];

    int m = (ini + fim)/2;
    int e =pos*2, d = pos*2 + 1;

    return max(query(e,ini,m,p,q),query(d,m+1,fim,p,q));
}

void solve(int kase)
{
    cout << "Testcase " << kase << ":\n";

    int n,m; cin >> n >> m;
    int house = m;
    for(int i = 1; i <= n; i++) cin >> v[i];

    build(1,1,n);

    int q; cin >> q;
    for(int i = 0; i < q; i++)
    {
        char type; cin >> type;

        if(type == 'A')
        {
            int k; cin >> k;
            house += k;
        }

        if(type == 'B')
        {
            int j,k; cin >> j >> k;
            update(1,1,n,j+1,k);
        }

        if(type == 'C')
        {
            int l, r; cin >> l >> r; l++; r++;
            cout << abs(house - query(1,1,n,l,r)) << "\n";
            // cerr << query(1,1,n,l,r) << "||\n";
        }
    }
    cout << "\n";
    // 0 - indexed, tem que corrigir nas querys
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    for(int i = 0; i < t; i++) solve(i);
}
