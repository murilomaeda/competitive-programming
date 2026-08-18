#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;
int pai[MAXN], sz[MAXN], sum[MAXN], certo[MAXN];
int cur = 0;

void build(int v)
{
    pai[v] = v;
    sz[v] = 1;
    sum[v] = v;
    certo[v] = v;
}

int find(int a)
{
    // a = certo[a];
    if(pai[a] == a) return a;
    return pai[a] = find(pai[a]);
}

void un(int a, int b)
{
    a = find(a);
    b = find(b);

    if(a == b) return;
    if(sz[a] < sz[b]) swap(a,b);

    pai[b] = a;
    sz[a] += sz[b];
    sum[a] += sum[b];
}

void op2(int a, int b)
{
    int paiA = find(certo[a]);

    if(paiA == find(certo[b])) return;

    certo[a] = cur;

    sz[cur] = 1;
    sum[cur] = a;
    pai[cur] = cur;

    cur++;

    sum[paiA] -= a;
    sz[paiA]--;

    un(certo[a],certo[b]);
}

void solve(int n,int k)
{
    for(int i = 1; i <= n; i++) build(i);
    cur = n+1;
    while(k--)
    {
        int type; cin >> type;
        if(type == 1)
        {
            int a,b; cin >> a >> b;
            un(certo[a],certo[b]);
        }

        if(type == 2)
        {
            int a,b; cin >> a >> b;
            op2(a,b);
        }

        if(type == 3)
        {
            int a; cin >> a;
            a = find(certo[a]);
            cout << sz[a] << " " << sum[a] << "\n";
        }
    }
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,k;
    while(cin >> n >> k)
    {
        solve(n,k);
    }
}
