#include<bits/stdc++.h>
using namespace std;

struct node
{
    int lz,sum,sign;
    node operator+(node outro)
    {
        node resp;
        resp.lz = 0;
        resp.sum = sum + outro.sum;
        return resp;
    }
}

void refresh(int pos,int ini, int fim)
{
    if()
}

void build(int pos, int ini, int fim)
{
    if(ini == fim)
    {
        seg[pos].sum = ini;
        seg[pos].sn = 1;
        seg[pos].lz = 0;
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = (pos*2) + 1;
    build(e,ini,m);
    build(d,m+1,fim);

    seg[pos] = seg[e] + seg[d];
}

int update(int pos, int ini, int fim, int y)
{
    refresh(pos, ini, fim);
    if()
    if(ini == fim)
    {
        int aux = seg[pos].sum;
        seg[pos].lz += 2*y;
        refresh(pos, ini, fim);
        return aux;
    }
    int m = (ini + fim)/2;
    int e = pos*2, d = (pos*2) + 1;

    s
}

void solve()
{
    int n; cin >> n;

}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--) solve();
}
