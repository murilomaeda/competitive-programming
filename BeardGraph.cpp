#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1e5 + 10;

struct node
{
    int mx,lz;

    node(int mx = 0, int lz = -1) : mx(mx), lz(lz) {}
};

node seg[MAXN*4];


void refresh(int pos, int ini, int fim)
{
    if(seg[pos].lz == -1) return;
    int num = seg[pos].lz;
    seg[pos].lz = -1;
    seg[pos].mx = num;

    if(ini != fim)
    {
        int m = (ini + fim)/2; 
        int e = pos*2, d = pos*2 + 1;

        seg[e].lz = num;
        seg[d].lz = num;
    }
}

int query(int pos, int ini, int fim, int id)
{
    refresh(pos,ini,fim);
    if(id < ini || id > fim) return 0;
    if(ini == fim) return seg[pos].mx;

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    return max(query(e,ini,m,id),query(d,m+1,fim,id));
}

void update(int pos, int ini, int fim, int p, int q, int val)
{
    refresh(pos,ini,fim);
    if(p > fim || q < ini) return;

    if(p <= ini && fim <= q)
    {
        seg[pos].lz = val;
        refresh(pos,ini,fim);
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    update(e,ini,m,p,q,val);
    update(d,m+1,fim,p,q,val);

    seg[pos].mx = max(seg[e].mx,seg[d].mx);
}

int get_left(int pos, int ini, int fim, int p, int q, int val)
{
    refresh(pos,ini,fim);

    if(q < ini or fim < p or seg[pos].mx <= val) return -1;

    if(ini == fim) return ini;

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;
    int x = get_left(e,ini,m,p,q,val);
    if(x != -1) return x;
    return get_left(d,m+1,fim,p,q,val); 
}

int prof[MAXN], spai[MAXN], tin[MAXN], tout[MAXN], grau[MAXN];
int t = 0;
vector<int> grafo[MAXN];
pair<int,int> edges[MAXN];
void dfs(int v, int p)
{
    prof[v] = prof[p] + 1;  

    tin[v] = ++t;

    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        dfs(viz,v);
    }
    tout[v] = t;
}

void seta(int v, int p, int val)
{
    spai[v] = val;

    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        seta(viz,v,val);
    }
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    int root = 1;
    for(int i = 1; i < N; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b); grau[a]++;
        grafo[b].push_back(a); grau[b]++;
        edges[i] = make_pair(a,b);
        if(grau[a] > grau[root]) root = a;
        if(grau[b] > grau[root]) root = b;
    }  

    dfs(root,root);
    for(int viz : grafo[root])
    {
        seta(viz,root,viz);
    }
    spai[root] = root;

    update(1,1,N,1,N,1);

    int Q; cin >> Q;
    while(Q--)
    {
        int type; cin >> type;

        if(type == 1)
        {
            int e; cin >> e;
            int p = edges[e].first, f = edges[e].second;
            if(prof[p] > prof[f]) swap(p,f);
            int atP = query(1,1,N,tin[p]), atF = query(1,1,N,tin[f]);
            int fim = get_left(1,1,N,tin[f],tout[f],atF);
            if(fim == -1) fim = tout[f] + 1;
            update(1,1,N,tin[f],fim - 1,atP);
        }
        else if(type == 2)
        {
            int e; cin >> e;
            int p = edges[e].first, f = edges[e].second;
            if(prof[p] > prof[f]) swap(p,f);
            int atF = query(1,1,N,tin[f]);
            int fim = get_left(1,1,N,tin[f],tout[f],atF);
            // cerr << fim << " " << prof[f] << "||\n";
            if(fim == -1) fim = tout[f] + 1;
            update(1,1,N,tin[f],fim - 1,prof[f]);
        }
        else
        {
            int a,b; cin >> a >> b;

            if(prof[a] > prof[b]) swap(a,b);

            if(a == root)
            {
                if(query(1,1,N,tin[b]) == 1) 
                {
                    cout << prof[b] - 1 << "\n";
                }
                else
                    cout << "-1\n";
            }
            else if(spai[a] != spai[b])
            {
                if(query(1,1,N,tin[a]) == 1 && query(1,1,N,tin[b]) == 1)
                    cout << prof[a] - 1 + prof[b] - 1 << "\n";
                else   
                    cout << "-1\n";
            }
            else if(spai[a] == spai[b])
            {
                if(query(1,1,N,tin[a]) == query(1,1,N,tin[b]))
                    cout << prof[b] - prof[a] << "\n";
                else 
                    cout << "-1\n";
            }
        }
    }
}   
