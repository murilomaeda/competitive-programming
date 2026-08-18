#include<bits/stdc++.h>
using namespace std;

#define ll long long
const int INF = 1e9 + 10;

struct dinitz{
    const bool scaling = false;
    int lim;
    struct edge{
        int to, cap, rev, flow;
        bool res;
        edge(int to_, int cap_, int rev_, bool res_)
            : to(to_), cap(cap_), rev(rev_), flow(0), res(res_) {}
    };

    vector<vector<edge>> g;
    vector<int> lev, beg;
    ll F;
    dinitz(int n) : g(n), F(0) {}

    void add(int a, int b, int c){
        g[a].emplace_back(b, c, g[b].size(), false);
        g[b].emplace_back(a, 0, g[a].size()-1, true);
    }
    bool bfs(int s, int t){
        lev = vector<int>(g.size(), -1); lev[s] = 0;
        beg = vector<int>(g.size(), 0);
        queue<int> q; q.push(s);
        while(q.size()){
            int u = q.front(); q.pop();
            for(auto& i:g[u]){
                if(lev[i.to]!=-1 or (i.flow==i.cap)) continue;
                if(scaling and i.cap - i.flow < lim) continue;
                lev[i.to] = lev[u] + 1;
                q.push(i.to);
            }
        }
        return lev[t] != -1;
    }
    int dfs(int v, int s, int f = INF){
        if(!f or v==s) return f;
        for(int& i = beg[v]; i<g[v].size(); i++){
            auto& e = g[v][i];
            if(lev[e.to]!=lev[v]+1) continue;
            int foi = dfs(e.to, s, min(f, e.cap - e.flow));
            if(!foi) continue;
            e.flow += foi, g[e.to][e.rev].flow -= foi;
            return foi;
        }
        return 0;
    }
    ll max_flow(int s, int t){
        for(lim = scaling ? (1<<30) : 1; lim; lim /= 2)
            while(bfs(s, t)) while(int ff = dfs(s, t)) F += ff;
        return F;
    }
};

vector<array<int,3>> arestas;
int custo[2010];
int P,R,C,tot;

bool check(int m)
{
    dinitz d(P + R + 2);

    for(auto cur : arestas)
    {
        if(cur[2] <= m)
        {
            d.add(cur[0],cur[1] + P,min(custo[cur[0]],custo[cur[1] + P]));
        }
    }

    for(int i = 1; i <= P; i++)
    {
        d.add(0,i,custo[i]);
    }

    for(int i = 1; i <= R; i++)
    {
        d.add(i + P,P + R + 1,custo[i + P]);
    }

    if(d.max_flow(0,P+R+1) == tot) return true;
    else return false;
}


int32_t main(){
    ios_base::sync_with_stdio(false); cin.tie(NULL);

     cin >> P >> R >> C;
    for(int i = 1; i <= P + R; i++) 
    {
        cin >> custo[i];
        if(i <= P) tot += custo[i];
    }

    for(int i = 1; i <= C; i++)
    {
        array<int,3> cur; cin >> cur[0] >> cur[1] >> cur[2];

        arestas.push_back(cur);
    }

    int l = 0, r = 1000001;

    if(!check(r))
    {
        cout << "-1\n";
        return 0;
    }

    while(l < r)
    {
        int m = (l + r)/2;

        if(check(m)) r = m;
        else l = m + 1; 
    }

    cout << r << "\n";
}