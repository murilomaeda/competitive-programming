#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;
int cor[MAXN], pai[MAXN];
vector<tuple<int,int,int>> queries;

void build(int v)
{
    pai[v] = v;
    cor[v] = 0;
}

int find(int v)
{
    if(pai[v] == v) return v;
    return pai[v] = find(pai[v]);
}

void un(int a, int b)
{
    a = find(a);
    b = find(b);

    pai[a] = b;
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,q; cin >> n >> q;
    for(int i = 1; i <= (n+1); i++) build(i);
    for(int i = 1; i <= q; i++)
    {
        int l,r,c; cin >> l >> r >> c;
        queries.emplace_back(l,r,c);
    }

    reverse(queries.begin(),queries.end());
    for(auto [l,r,c] : queries)
    {
        int cur = l;
        while(cur <= r)
        {
            if(pai[cur] == cur)
            {
                cor[cur] = c;
                un(cur,cur+1);
                // cerr << "aq";
            }
            cur = pai[cur];
            // cerr << pai[cur] << "\n";
        }
    }

    for(int i = 1; i <= n; i++) cout << cor[i] << "\n";

}
