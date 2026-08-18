#include<bits/stdc++.h>
#define int long long
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
using namespace std;
#define INF 0x3f3f3f3f3f3f3f3f
const int MAXN = 1e5 + 10;

int edges[MAXN];
vector<pair<int,int>> grafo[MAXN];
int dist[MAXN];

int N,M,Q;
void dj()
{
    dist[1] = 0;
    for(int i = 2; i <= N; i++) dist[i] = INF;
 
    priority_queue<pair<int,int>> pq;
    pq.emplace(0LL,1);
 
    while(pq.size())
    {
        auto [ndist,cur] = pq.top(); pq.pop();
        if(-ndist > dist[cur]) continue;
        for(auto [idx, w] : grafo[cur]) if(dist[idx] > dist[cur] + edges[w]) {
            dist[idx] = dist[cur] + edges[w];
            pq.emplace(-dist[idx],idx);
        }
        
    }
}

int read_int() {
    bool minus = false;
    int result = 0;
    char ch;
    ch = getchar();
    while(1)
    {
        if(ch == '-') break;
        if(ch >= '0' && ch <= '9') break;
        ch = getchar();
    }

    if(ch == '-') minus = true;
    else result = ch - '0';
    while(1)
    {
        ch = getchar();
        if(ch < '0' || ch > '9') break;
        result = result*10 + (ch - '0');
    }
    if(minus) return -result;
    else return result;
}

int32_t main()
{
    //cin.tie(0)->sync_with_stdio(0);
    N = read_int(), M = read_int(), Q = read_int();
    // cin >> N >> M >> Q;

    for(int i = 1; i <= M; i++)
    {
        int a,b,c;
        a = read_int(), b = read_int(), c = read_int();
        edges[i] = c;
        grafo[a].push_back({b,i});
    }

    int last = 2;
    while(Q--)
    {
        int type; cin >> type;

        if(type == 1)
        {
            int v; v = read_int();
            if(last == 2) dj();
            if(dist[v] != INF) cout << dist[v] << "\n";
            else cout << "-1\n";
           
        }
        else
        {
            int cnt; cin >> cnt;
            for(int i = 1; i <= cnt; i++) 
            {
                int aux; aux = read_int();
                edges[aux]++;
            }
        }

        last = type;

    }
}