#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN=200005;
vector<int>g[MAXN];
int sz[MAXN];
int dist[MAXN];
int n;
int centroid=-1;
vector<ll>BFS(int start, int proibido)
{
    vector<ll>cnt;
    queue<int>q;
    vector<int>vis;
    dist[start]=0;
    q.push(start);
    while(!q.empty())
    {
        int u=q.front();
        q.pop();
        vis.push_back(u);
        int d=dist[u];
        if(d>=cnt.size())
        {
            cnt.push_back(0);
        }
        cnt[d]++;
        for(int v:g[u])
        {
            if(v!=proibido&&dist[v]==-1)
            {
                dist[v]=dist[u]+1;
                q.push(v);
            }
        }
        
    }
    for(int u:vis)
        {
            dist[u]=-1;
        }
    return cnt;
}
void dfs(int u, int p, vector<int>&order)
{
    order.push_back(u);
    sz[u]=1;
    bool cent=true;
    for(int v:g[u])
    {
        if(v!=p)
        {
            dfs(v,u,order);
            sz[u]+=sz[v];
            if(sz[v]>n/2)cent=false;

        }
    }
    if(n-sz[u]>n/2)cent=false;
    if(cent)centroid=u;
}
void dfs_root(int u, int p)
{
    sz[u]=1;
    for(int v:g[u])
    {
        if(v!=p){dfs_root(v,u);sz[u]+=sz[v];}
    }
}
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin>>n;
    for(int i=1;i<n;i++)
    {
        int a,b;
        cin>>a>>b;
        g[a].push_back(b);
        g[b].push_back(a);
    }
    for(int i=1;i<=n;i++)
    {
        dist[i]=-1;
    }
    vector<int>temp;
    dfs(1,0,temp);
    dfs_root(centroid,0);
    ll resp=0;
    if(n%2==0)
    {
        int meio=-1;
        for(int v:g[centroid])
        {
            if(sz[v]==n/2)
            {
                meio=v;
                break;
            }
        }
        if(meio!=-1)
        {
            vector<ll>D1=BFS(meio,centroid);
            vector<ll>D2=BFS(centroid,meio);
            ll limite=min(D1.size(),D2.size());
            for(ll i=0;i<limite;i++)
            {
                resp+=1LL*D1[i]*D2[i];
            }

        }

    }
    for(int c=1;c<=n;c++)
    {
        vector<pair<int,int>>filhos;
        for(int v:g[c])
        {
            if(sz[v]<sz[c])
            {
                filhos.push_back({sz[v],v});
            }
        }
        sort(filhos.begin(),filhos.end());
        int qnt=filhos.size();
        for(int i=0;i<qnt;i++)
        {
            int j=i;
            while(j<qnt&&filhos[j].first==filhos[i].first)
            {
                j++;
            }
            if(j-i>=2)
            {
                vector<int>soma;
                for(int k=i;k<j;k++)
                {
                    vector<ll>d_filho=BFS(filhos[k].second,c);
                    if(soma.size()<=d_filho.size())
                    {
                        soma.resize(d_filho.size(),0);
                    }
                    for(int d=0;d<d_filho.size();d++)
                    {
                        resp+=soma[d]*d_filho[d];
                    }
                    for(int d=0;d<d_filho.size();d++)
                    {
                        soma[d]+=d_filho[d];
                    }
                }
                
            }
            i=j;
        }

    }
    cout<<resp<<"\n";
}