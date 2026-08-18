#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e6 + 10;
#define ll long long

namespace func_graph
{
    int n;
    int f[MAXN], vis[MAXN], d[MAXN];
    int p[MAXN], pp[MAXN], rt[MAXN], pos[MAXN],raiz[MAXN];
    int sz[MAXN], comp;
    vector<vector<int>> ciclo;
    ll val[MAXN],jmp[MAXN],seg[MAXN*2];

    ll op(ll a, ll b) {return a + b;}
    void dfs(int i, int t = 2)
    {
        vis[i] = t;
        if(vis[f[i]] >= 2)
        {
            d[i] = 0, rt[i] = comp, raiz[i] = i;
            sz[comp] = t - vis[f[i]] + 1;
            p[i] = pp[i] = i, jmp[i] = val[i];
            ciclo.emplace_back();
            ciclo.back().push_back(i);
        }
        else
        {
            if(!vis[f[i]]) dfs(f[i],t+1);
            rt[i] = rt[f[i]];
            if(sz[comp] + 1)
            {
                d[i] = 0;
                p[i] = pp[i] = i, jmp[i] = val[i];
                raiz[i] = i;
                ciclo.back().push_back(i);
            }
            else
            {
                d[i] = d[f[i]] + 1, p[i] = f[i];
                raiz[i] = raiz[f[i]];
                pp[i] = 2*d[pp[f[i]]] == d[pp[pp[f[i]]]] + d[f[i]] ? pp[pp[f[i]]] : f[i];
                jmp[i] = pp[i] == f[i] ? val[i] : op(val[i],op(jmp[f[i]],jmp[pp[f[i]]]));
            }
        }

        if(f[ciclo[rt[i]][0]] == i) comp++;
        vis[i] = 1;
    }

    void build(vector<int> f_, vector<int> val_ = {})
    {
        n = f_.size(), comp = 0;
        if(!val_.size()) val_ = f_;
        for(int i = 0; i < n; i++)
        {
            f[i] = f_[i], val[i] = val_[i], vis[i] = 0, sz[i] = -1;
        }
        ciclo.clear();
        for(int i = 0; i < n; i++) if(!vis[i]) dfs(i);
        int t = 0;
        for(auto& c : ciclo)
        {
            reverse(c.begin(),c.end());
            for(int j : c)
            {
                pos[j] = t;
                seg[n + t] = val[j];
                t++;
            }
        }
        for(int i = n -1; i; i--) seg[i] = op(seg[2*i],seg[2*i + 1]);
    }

    int f_k(int i, ll k)
    {
        while(d[i] and k)
        {
            int big = d[i] - d[pp[i]];
            if(big <= k) k -= big, i = pp[i];
            else k--, i = p[i];
        }
        if(!k) return i;
        return ciclo[rt[i]][(pos[i] - pos[ciclo[rt[i]][0]] + k)%sz[rt[i]]];

    }
};


void solve()
{
    int N,M; cin >> N >> M;
    vector<string> grid(N + 1),dir(N + 1);
    vector<vector<int>> id(N + 1);
    vector<pair<int,int>> rev(N*M + 1);
    vector<int> f_(N*M + 1);
    vector<int> marc(N*M + 1);

    int cnt = 0;
    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < M; j++)
        {
            id[i].push_back(cnt);
            rev[cnt] = {i,j};
            cnt++;

        }
    }

    for(int i = 0; i < N; i++)
        cin >> grid[i];
    for(int i = 0; i < N; i++)
        cin >> dir[i];

    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < M; j++)
        {
            if(dir[i][j] == 'U') f_[id[i][j]] = id[i - 1][j];
            if(dir[i][j] == 'D') f_[id[i][j]] = id[i + 1][j];
            if(dir[i][j] == 'L') f_[id[i][j]] = id[i][j - 1];
            if(dir[i][j] == 'R') f_[id[i][j]] = id[i][j + 1];
        }
    }
    func_graph::build(f_);
    int resp = 0;
    for(auto& c : func_graph::ciclo) resp += (int) c.size();

    int preto = 0;  
    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < M; j++)
        {
            // cerr << f_[id[i][j]] << " ";
            if(grid[i][j] == '0')
            {
                int p = func_graph::d[id[i][j]];
                if(p == 0) preto++;
                else
                {
                    int noCiclo = func_graph::raiz[id[i][j]];
                    int tam = func_graph::ciclo[func_graph::rt[noCiclo]].size();
                    int ant = func_graph::f_k(noCiclo,tam - p%tam);
                    // cerr << id[i][j] << " " << noCiclo << " " << tam -p%tam << "||\n";
                    // cerr << id[i][j] << " " << noCiclo << "||\n";
                    if(grid[rev[ant].first][rev[ant].second] == '1' && marc[ant] == 0) {preto++; marc[ant] = 1;}
                }      
            }
        }
        // cerr << "\n";
    }

    cout << resp << " " << preto << "\n";
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t; cin >> t;
    while(t--)
    {
        solve();
    }
}
