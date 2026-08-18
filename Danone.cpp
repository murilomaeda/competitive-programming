#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e6 + 10;

int pai[MAXN], weight[MAXN], val[MAXN], sz[MAXN];

int find(int v)
{
    if(pai[v] == v) return v;

    int aux = find(pai[v]);

    val[v] = val[pai[v]] + weight[v];

    weight[v] = val[v];

    return pai[v] = aux;
}

void un(int a, int b, int w)
{
    int ora = a, orb = b;
    a = find(a);
    b = find(b);

    if(a == b) return;

    if(sz[a] < sz[b]) {swap(a,b); swap(ora,orb);}

    sz[a] += sz[b];
    pai[b] = a;

    if(ora > orb)
    {
        weight[b] = val[ora] - val[orb] - w;
    }
    else
    {
        weight[b] = val[ora] - val[orb] + w;
    }
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,q; cin >> n >> q;

    for(int i = 1; i <= n; i++)
    {
        sz[i] = 1;
        pai[i] = i;
    }

    for(int i = 0; i < q; i++)
    {
        char type; cin >> type;

        if(type == 'L')
        {
            int a,b,w; cin >> a >> b >> w;
            if(a < b) swap(a,b);
            b--;
            un(a,b,w);
        }
        else
        {
            int a,b; cin >> a >> b;
            if(a < b) swap(a,b);
            b--;
            if(find(a) != find(b)) {cout << "Esquecido\n"; continue;}


            cout << val[a] - val[b] << "\n";
        }
    }
}
