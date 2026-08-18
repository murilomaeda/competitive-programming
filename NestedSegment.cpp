#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5+10;
int seg[MAXN*4];
pair<int,int> inter[MAXN];
int v[MAXN];
int resp[MAXN];

void update(int pos, int ini, int fim, int id)
{
    if(id < ini || id > fim) return;
    if(ini == fim)
    {
        seg[pos] = 1;
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    update(e,ini,m,id);
    update(d,m+1,fim,id);

    seg[pos] = seg[e] + seg[d];
}

int query(int pos, int ini, int fim, int p, int q)
{
    if(p > fim || q < ini) return 0;

    if(p <= ini && fim <= q) return seg[pos];

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    return query(e,ini,m,p,q) + query(d,m+1,fim,p,q);

}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    for(int i = 1; i <= 2*n; i++)
    {
        cin >> v[i];
        if(inter[v[i]].first == 0)
            inter[v[i]] = make_pair(i,0);
        else
            inter[v[i]] = make_pair(inter[v[i]].first,i);
    }

    for(int i = 1; i <= 2*n; i++)
    {
        if(inter[v[i]].first == i) continue;
        else
        {
            resp[v[i]] = query(1,1,n*2,inter[v[i]].first,inter[v[i]].second);
            update(1,1,n*2,inter[v[i]].first);
        }
    }

    for(int i = 1; i <= n; i++) cout << resp[i] << " ";
}
