#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int MAXN = 3e5 + 10;

struct node
{
    int lzsum, mn, idmn;

    node operator+(node outro)
    {
        node resp;
        resp.lzsum = 0;
        resp.mn = min(mn, outro.mn);
        if(mn < outro.mn) resp.idmn = idmn;
        else resp.idmn = outro.idmn;
        return resp;
    }
};

node seg[MAXN*4];
int v[MAXN];

void build(int pos, int ini, int fim)
{
    if(ini == fim)
    {
        seg[pos].mn = v[ini];
        seg[pos].lzsum = 0;
        seg[pos].idmn = ini;
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    build(e,ini,m);
    build(d,m+1,fim);

    seg[pos] = seg[e] + seg[d];
}

void refresh(int pos, int ini, int fim)
{
    if(seg[pos].lzsum == 0) return;

    int num = seg[pos].lzsum;
    seg[pos].lzsum = 0;

    seg[pos].mn += num;

    int e = pos*2, d = pos*2 + 1;

    seg[e].lzsum += num;
    seg[d].lzsum += num;
}

void update(int pos, int ini, int fim, int p, int q, int val)
{
    refresh(pos,ini,fim);
    if(p > fim || q < ini) return;

    if(p <= ini && fim <= q)
    {
        seg[pos].lzsum += val;
        refresh(pos,ini,fim);
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    update(e,ini,m,p,q,val);
    update(d,m+1,fim,p,q,val);

    refresh(e,ini,m);
    refresh(d,m+1,fim);

    seg[pos] = seg[e] + seg[d];
}

node nulo;
node query(int pos, int ini, int fim, int p, int q)
{
    refresh(pos,ini,fim);
    if(p > fim || q < ini) return nulo;

    if(p <= ini && fim <= q) return seg[pos];

    int m = (ini + fim)/2;
    int e = pos*2,d = pos*2 + 1;

    if(seg[e].mn < seg[d].mn) return seg[e];
    return seg[d];
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    nulo.mn = INF;
    int n,q; cin >> n >> q;

    int sum = 0;
    for(int i = 1; i <= n; i++)
    {
        int type,g; cin >> type >> g;

        if(type == 1) g *= -1;

        v[i] += v[i-1];
        v[i] += g;
        sum += g;
    }

    build(1,1,n);

    int resp = query(1,1,n,1,n).idmn + 1;
    if(resp > n) resp %= n;

    if(sum < 0) cout << "0\n";
    else cout << resp << "\n";

    while(q--)
    {
        int type,id,g; cin >> type >> id >> g;

        if(type == 1) g *= -1;

        update(1,1,n,id,n,g);
        sum += g;

        resp = query(1,1,n,1,n).idmn + 1;
        if(resp > n) resp %= n;

        if(sum < 0) cout << "0\n";
        else cout << resp << "\n";
    }
}
