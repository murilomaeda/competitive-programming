#include<bits/stdc++.h>
#define ff first
#define ss second
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 1e5 + 10;
int n = 0;
vector<int> grafo[MAXN];
int bonga[MAXN];
int dist[2][MAXN];

struct calc
{
    int ini;

    void bfs()
    {
        for(int i = 1; i <= n; i++)
        {
            dist[0][i] = 0;
            dist[1][i] = 0;
        }

        dist[0][ini] = 1;
        //id anc type
        queue<pair<int,pair<int,int>>> q;
        q.push({ini,{0,0}});

        int resp = 1;
        while(!q.empty())
        {
            auto cur = q.front();
            q.pop();

            for(int viz : grafo[cur.ff])
            {
                    if(viz > cur.ss.ff)
                    {
                        dist[1 - cur.ss.ss][viz] = dist[cur.ss.ss][cur.ff] + 1;
                        q.push({viz,{cur.ff,1 - cur.ss.ss}});
                        resp = max(resp,dist[1 - cur.ss.ss][viz]);
                    }
            }
        }
        bonga[ini] = resp;

    }

};


int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int m; cin >> n >> m;
    for(int i = 0; i < m; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    for(int i = 1; i <= n; i++)
    {
        calc aux;
        aux.ini = i;
        aux.bfs();
        // cerr << "\n";
    }

    for(int i = 1; i <= n; i++) cout << bonga[i] << " ";
}
