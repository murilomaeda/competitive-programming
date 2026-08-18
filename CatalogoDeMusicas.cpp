#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5+ 10;

map<string,int> dicio;
vector<int> grafo[MAXN];
int dp[MAXN], sz[MAXN], tam[MAXN], prof[MAXN], leaves[MAXN];
int otle,totle;

void dfs(int v, int pai)
{
    for(int viz: grafo[v])
    {
        if(viz == pai) continue;
        dfs(viz,v);
        sz[v] += sz[viz];
        leaves[v] += leaves[viz]
    }
}

void calc(int v, int pai)
{
    for(int viz: grafo[v])
    {
        if(v)
    }
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    int curid = 1;
    prof[0] = 1;
    for(int i = 1; i < n; i++)
    {
        string s;
        int pai = 0;
        while(getline(stdin,s,'/'))
        {
            if(dicio[s] == 0)
            {
                dicio[s] = curid;
                curid++;
                prof[dicio[s]] = prof;
                prof++;
                tam[dicio[s]] = s.length();
                sz[dicio[s]] = 1;
            }

            grafo[pai].push_back(dicio[s]);
            prof[dicio[s]] = prof[pai] + 1;

            pai = dicio[s];
        }
    }

    dfs(0,0);

    totle = 0;
    for(int x: grafo[0])
    {
        totle += leaves[x];
    }

}
