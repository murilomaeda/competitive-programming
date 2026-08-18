#include<bits/stdc++.h>
#define int long long
#define ff first
#define ss second
using namespace std;
int T;
const int MAXN = 1e6 + 10;
int n,m,k;
int v[MAXN], preco[MAXN], marc[MAXN], resp[MAXN], block[MAXN];
multiset<int> custo;
vector<pair<int,pair<int,int>>> queries;

bool cmp(pair<int,pair<int,int>> p, pair<int,pair<int,int>> q)
{
    pair<int,int> a = p.ss, b = q.ss;
    if(block[a.ff] == block[b.ff]) return (block[a.ff]%2 == 0 ? a.ss < b.ss : a.ss > b.ss);
    return block[a.ff] < block[b.ff];
}

void add(int id)
{
    marc[v[id]]++;
    // cerr << v[id] << "||\n";
    if(marc[v[id]] == k) {custo.insert(k * preco[v[id]]);}
}

void rm(int id)
{
    marc[v[id]]--;
    if(marc[v[id]] == k - 1) {custo.erase(custo.find(preco[v[id]]*k));}
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> n >> m >> k;
    T = sqrt(n) + 1;

    for(int i = 1; i <= m; i++)
    {
        cin >> preco[i];
        block[i] = i/T;
    }

    for(int i = 1; i <= n; i++)
    {
        cin >> v[i];
    }

    int q; cin >> q;

    for(int i = 1; i <= q; i++)
    {
        int l,r; cin >> l >> r;
        queries.push_back({i,{l,r}});
    }

    sort(queries.begin(), queries.end(), cmp);

    int l = 1, r = 2; add(1); add(2);

    for(auto cur : queries)
    {
        pair<int,int> lim = cur.ss;

        if(l != lim.ff)
        {
            while(l < lim.ff) rm(l++);
            while(l > lim.ff) add(--l);
            // add(lim.ff);
        }

        if(r != lim.ss)
        {
            while(r > lim.ss) rm(r--);
            while(r < lim.ss) add(++r);
            // add(lim.ss);
        }

        // cerr << l << " " << r << "\n";

        if(custo.empty()) resp[cur.ff] = -1;
        else resp[cur.ff] = *custo.begin();
        // cerr << "binga";
    }

    for(int i = 1; i <= q; i++)
    {
        cout << resp[i] << "\n";
    }
}
