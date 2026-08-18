#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
map<vector<int>,int> mphash;
int novo_id[400010];
struct tree {
    int n;
    vector<vector<int>> g;
    vector<int> sz, cs;

    tree(int n_) : n(n_), g(n_), sz(n_) {}

    void dfs_centroid(int v, int p) {
        sz[v] = 1;
        bool cent = true;

        for(int u : g[v]) if(u != p) {
            dfs_centroid(u, v), sz[v] += sz[u];
            if(sz[u] > n/2) cent = false;
        }
        if(cent and n - sz[v] <= n/2) cs.push_back(v);
    }

    int fhash(int v, int p) {
        vector<int> h;
        for(int u : g[v]) if(u != p) h.push_back(fhash(u,v));
        sort(h.begin(), h.end());
        if(!mphash.count(h)) mphash[h] = mphash.size();
        return mphash[h];
    }

    ll thash() {
        cs.clear();
        dfs_centroid(0,-1);
        if(cs.size() == 1) return fhash(cs[0],-1);
        ll h1 = fhash(cs[0], cs[1]), h2 = fhash(cs[1], cs[0]);
        return (min(h1,h2) << 30) + max(h1,h2);
    }
};
void dfs_sz(int u, int p, tree &T,vector<int>&sz)
{
    sz[u]=1;
    for(int v:T.g[u])
    {
        if(v!=p)
        {
            dfs_sz(v,u,T,sz);
            sz[u]+=sz[v];
        }
    }
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n;
    cin>>n;
    vector<tree>floresta;
    vector<ll>hash_arvores(n);
    map<ll,int>freq_hash;
    for(int i=0;i<n;i++)
    {
        int k;
        cin>>k;
        tree t(k);
        for(int e=0;e<k-1;e++)
        {
            int u,v;
            cin>>u>>v;
            u--;v--;
            t.g[u].push_back(v);
            t.g[v].push_back(u);
    // cerr << "here\n";
        }
        floresta.push_back(t);
        ll h=t.thash();
        hash_arvores[i]=h;
        freq_hash[h]++;
    }
    for(int i=0;i<n;i++)
    {
        tree &T=floresta[i];
        int V=T.n;
        ll resp=0;
        vector<int>sz(V,0);
        dfs_sz(0,-1,T,sz);
        for(int d=1;d<=V;d++){
            if(V%d!=0)continue;
            int cortes=0;
            for(int u=0;u<V;u++)
            {
                if(sz[u]%d==0)
                {
                    cortes++;
                }
            }
            if(cortes!=V/d)continue;
            bool iso=true;
            ll hash_padrao=-1;
            vector<bool>vis(V,false);
            for(int j=0;j<V;j++)novo_id[j]=-1;
            for(int raiz=0;raiz<V;raiz++)
            {
                if(vis[raiz])continue;
                vector<int>pedaco;
                vector<int>fila={raiz};
                vis[raiz]=true;
                while(!fila.empty())
                {
                    int u=fila.back();fila.pop_back();
                    pedaco.push_back(u);
                    for(int viz:T.g[u])
                    {
                        if(vis[viz])continue;
                        int filho=(sz[u]<sz[viz])?u:viz;
                        if(sz[filho]%d==0)
                        {
                            continue;
                        }
                        vis[viz]=true;
                        fila.push_back(viz);
                    }
                }
                for(int j=0;j<d;j++)
                {
                    novo_id[pedaco[j]]=j;
                }
                tree pequena(d);
                for(int u:pedaco)
                {
                    for(int vizinho:T.g[u])
                    {
                        if(novo_id[vizinho]!=-1&&u<vizinho)
                        {
                            pequena.g[novo_id[u]].push_back(novo_id[vizinho]);
                            pequena.g[novo_id[vizinho]].push_back(novo_id[u]);
                        }
                    }
                }
                for(int u:pedaco)novo_id[u]=-1;
                ll comparador=pequena.thash();
                if(hash_padrao==-1)
                {
                    hash_padrao=comparador;

                }
                else if(hash_padrao!=comparador)
                {
                    iso=false;
                    break;
                }

            }
            if(iso)
            {
                int qntd=freq_hash[hash_padrao];
                if(hash_padrao==hash_arvores[i])qntd--;
                resp+=qntd;
            }
        }
        cout<<resp<<" ";
    }
    cout<<"\n";

}