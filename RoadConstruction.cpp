#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;

int pai[MAXN], sz[MAXN];
int comp,maior;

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

    comp--;
    maior = max(maior, sz[a]);
    // cerr << "binga";

}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n,m; cin >> n >> m;

    comp = n;
    maior = 1;

    for(int i = 1; i <= n; i++)
    {
        sz[i] = 1;
        pai[i] = i;
    }

    for(int i = 0; i < m; i++)
    {
        int a,b; cin >> a >> b;

        un(a,b);

        cout << comp << " " << maior << "\n";
    }
}
