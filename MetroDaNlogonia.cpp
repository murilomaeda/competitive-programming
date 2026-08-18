#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;
vector<int> circ[MAXN];
vector<int> quad[MAXN];

struct dfs
{
    // 0 == circulo
    // 1 == quadrado
    int type,nodes = 0;

    dfs(int a = 0, int b = 0) : type(a), nodes(b) {}

    vector<int> dist;
    // {dist,fera mais longe}
    pair<int,int> resp = {0,1};

    void preset()
    {
        while(dist.size() < nodes + 2) dist.push_back(0);
    }

    void func(int v, int p)
    {
        // cerr << v << "||\n";
        dist[v] = dist[p] + 1;
        if(dist[v] > resp.first) resp = {dist[v],v};

        if(type == 0)
        {
            for(int viz : circ[v])
            {
                if(viz == p) continue;

                func(viz,v);
            }
        }
        else
        {
            for(int viz : quad[v])
            {
                if(viz == p) continue;

                func(viz,v);
            }
        }
    }

    int center(int v)
    {
        if(dist[v] == (resp.first + 1)/2) return v;

        if(type == 0)
        {
            for(int viz : circ[v])
            {
                if(dist[viz] < dist[v]) {return center(viz); break;}
            }
        }
        else
        {
            for(int viz : quad[v])
            {
                if(dist[viz] < dist[v]) {return center(viz); break;}
            }
        }
    }

    pair<int,int> get()
    {
        return resp;
    }
};
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m; cin >> n >> m;

    for(int i = 1; i < n; i++)
    {
        int a,b; cin >> a >> b;
        circ[a].push_back(b);
        circ[b].push_back(a);
    }

    for(int i = 1; i < m; i++)
    {
        int a,b; cin >> a >> b;
        quad[a].push_back(b);
        quad[b].push_back(a);
    }

    dfs circPri(0,n), circSec(0,n); circPri.preset(); circSec.preset();
    dfs quadPri(1,m), quadSec(1,m); quadPri.preset(); quadSec.preset();

    circPri.func(1,1);
    int extCirc = circPri.get().second;

    circSec.func(extCirc,extCirc);
    int circCent = circSec.center(circSec.get().second);

    quadPri.func(1,1);
    int extQuad = quadPri.get().second;

    quadSec.func(extQuad,extQuad);
    int quadCent = quadSec.center(quadSec.get().second);

    cout << circCent << " " << quadCent;

}
