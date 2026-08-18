#include<bits/stdc++.h>
#define ff first
#define ss second
using namespace std;
const int MAXN = 2e5 + 10;
vector<pair<int,int>> edges, queries, ans;
vector<pair<int,int>> check; // mid & id
int pai[MAXN], sz[MAXN];

void build(int v)
{
    pai[v] = v;
    sz[v] = 1;
}


int find(int v) {return pai[v] == v ? v : find(pai[v]);}

void un(int a, int b)
{
    a = find(a);
    b = find(b);
    if(sz[a] < sz[b]) swap(a,b);

    pai[b] = a;
    sz[a] += b;
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m,q; cin >> n >> m >> q;
    for(int i = 0; i < m; i++)
    {
        int a,b; cin >> a >> b;
        edges.emplace_back(a,b);
    }

    for(int i = 1; i <= q; i++)
    {
        int a,b; cin >> a >> b;
        queries.emplace_back(a,b);
        ans.emplace_back(1,m);
        check.emplace_back((1+m)/2,i-1);
    }

    int cnt = log(m) + 10;
    while(cnt--)
    {
        for(int i = 1; i <= n; i++) build(i);
        sort(check.begin(),check.end());

        int id = 0;
        for(int i = 1; i <= m; i++)
        {
            auto curEdge = edges[i-1];
            un(curEdge.ff,curEdge.ss);
            while(check[id].ff == i)
            {
                int idQuerie = check[id].ss;
                if(ans[idQuerie].ff == ans[idQuerie].ss) {id++; continue;}
                if(find(queries[idQuerie].ff) == find(queries[idQuerie].ss))
                {
                    ans[idQuerie].ss = i;
                    check[id].ff = (ans[idQuerie].ff + ans[idQuerie].ss)/2;
                }
                else
                {
                    ans[idQuerie].ff = i + 1;
                    check[id].ff = (ans[idQuerie].ff + ans[idQuerie].ss)/2;
                }
                id++;
            }
        }
    }

    for(int i = 0; i < q; i++)
    {
        if(queries[i].ff == queries[i].ss) cout << "0\n";
        else if(find(queries[i].ff) == find(queries[i].ss)) cout << min(ans[i].ff,ans[i].ss) << "\n";
        else cout << "-1\n";
    }
}
