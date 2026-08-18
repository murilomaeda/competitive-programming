#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;
struct node
{
    int qtd = 0,sum = 0;

    node operator+(node outro)
    {
        node resp;
        resp.qtd = qtd + outro.qtd;
        resp.sum = sum + outro.sum;
        return resp;
    }
};

node seg[MAXN*4];

void update(int pos, int ini, int fim, int id, int val)
{
    if(id < ini || id > fim) return;

    if(ini == fim)
    {
        seg[pos].qtd += val;
        seg[pos].sum += val*ini;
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

    if(p <= ini && fim <= q) return seg[pos].sum;

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);
}

int sqtd(int pos, int ini, int fim, int p, int q)
{
    if(p > fim || q < ini) return 0;

    if(p <= ini && fim <= q) return seg[pos].qtd;

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    return sqtd(e,ini,m,p,q) + sqtd(d,m+1,fim,p,q);
}
int bsearchp(int pos, int ini, int fim, int s)
{
    if(ini == fim) return ini;

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    if(seg[e].qtd >= s) return bsearchp(e,ini,m,s);
    else return bsearchp(d,m+1,fim,s - seg[e].qtd);
}

int bsearchs(int pos, int ini, int fim, int s)
{
    if(ini == fim) return ini;

    int m = (ini + fim)/2;
    int e = pos*2,d = pos*2 + 1;

    if(seg[d].qtd >= s) return bsearchs(d,m+1,fim,s);
    else return bsearchs(e,ini,m,s - seg[d].qtd);
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n,q; cin >> n >> q;

    int tot = n;
    for(int i = 1; i <= n; i++)
    {
        int x,y; cin >> x >> y;
        update(1,0,n,x,1);
    }

    int id1 = bsearchp(1,0,n,tot/2);
    int id2 = bsearchs(1,0,n,tot/2);

    int resp = 0;
    resp += query(1,0,n,id2,n) - (sqtd(1,0,n,id2,n) - tot/2)*id2;
    resp -= query(1,0,n,1,id1) - (sqtd(1,0,n,1,id1) - tot/2)*id1;

    // cerr << query(1,0,n,id2,n) << " " << query(1,0,n,1,id1)<< "\n";

    cout << resp << "\n";

    while(q--)
    {
        int type; cin >> type;
        int x,y; cin >> x >> y;
        update(1,0,n,x,type);

        if(type == 1) tot++;
        else tot--;

        int id1 = bsearchp(1,0,n,tot/2);
        int id2 = bsearchs(1,0,n,tot/2);

        resp = 0;
        resp += query(1,0,n,id2,n) - (sqtd(1,0,n,id2,n) - tot/2)*id2;
        resp -= query(1,0,n,1,id1) - (sqtd(1,0,n,1,id1) - tot/2)*id1;

        if(tot == 1) resp = 0;
        cout << resp << "\n";
    }
}
