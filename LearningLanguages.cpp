#include<bits/stdc++.h>
using namespace std;
const int MAXN = 210;

int pai[MAXN], sz[MAXN];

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
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n,m; cin >> n >> m;

    for(int i = 1; i <= (n + m + 1); i++)
    {
        sz[i] = 1;
        pai[i] = i;
    }

    int zeros = 0;
    for(int i = 1; i <= n; i++)
    {
        int k; cin >> k;
        if(k == 0) zeros++;

        for(int j = 0; j < k; j++)
        {
            int lang; cin >> lang;

            un(m + i, lang);
        }
    }

    set<int> aux;
    for(int i = 1; i <= n; i++)
        aux.insert(find(m + i));

    if(zeros == n) cout << n;
    else cout << aux.size() - 1;
}
