#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF = 0x3f3f3f3f3f3f3f3f;
const int MAXN = 1e5 + 10;
array<vector<pair<int, int>>, MAXN> grafo;
array<int, MAXN> Dist, pai;

void dijkstra(const vector<int>& special)
{
    Dist.fill(INF);
    set<pair<int, int>> fora;

    for (auto x : special)
    {
        Dist[x] = 0; pai[x] = x;
        fora.emplace(0, x);
    }

    while (!fora.empty())
    {
        auto [d, cur] = *fora.begin(); fora.erase(fora.begin());

        for (auto [viz, p] : grafo[cur])
        {
            if (Dist[viz] > d + p)
            {
                fora.erase(make_pair(Dist[viz], viz));
                pai[viz] = pai[cur];
                fora.emplace(Dist[viz] = d + p, viz);
            }
        }
    }
}

int32_t main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int N, M, K;
    cin >> N >> M >> K;
    vector<int> special(K);
    for (auto &x : special) cin >> x;

    vector<tuple<int, int, int>> arestas(M);
    for (auto &[x, y, p] : arestas)
    {
        cin >> x >> y >> p;
        grafo[x].emplace_back(y, p);
        grafo[y].emplace_back(x, p);
    }

    dijkstra(special);

    int resp = INF;
    for (auto [x, y, p] : arestas)
        if (pai[x] != pai[y])
            resp = min(resp, Dist[x] + p + Dist[y]);

    cout << resp << '\n';
}
