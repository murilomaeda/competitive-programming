#include<bits/stdc++.h>
using namespace std;

int N,Q;

const int MAXN = 2e5 + 10;
const int LOG = 21;

int val[MAXN],prof[MAXN],sub[MAXN],tin[MAXN],dp[MAXN][LOG],chain[MAXN];
vector<int> grafo[MAXN];
int seg[MAXN*4];
int lca(int u, int v)
{
    if(prof[u] < prof[v]) swap(u,v);

    int dist = prof[u] - prof[v];

    for(int i = 0; i < LOG; i++)
    {
        if(dist & (1 << i))
        {
            u = dp[u][i];
        }
    }

    if(u == v) return v;

    for(int i =  LOG - 1; i > 0; i--)
    {
        if(dp[u][i] != dp[v][i])
        {
            u = dp[u][i];
            v = dp[v][i];
        }
    }

    return dp[u][0];
}


void dfsInit(int v, int p)
{
    dp[v][0] = p;
    prof[v] = prof[p] + 1;
    sub[v] = 1;

    for(int i = 0; i < grafo[v].size(); i++)
    {
        int viz = grafo[v][i];

        if(viz == p)
            continue;

        dfsInit(viz,v);
        sub[v] += sub[viz];

        if(grafo[v][0] == p || sub[viz] > sub[grafo[v][0]])
            swap(grafo[v][0],grafo[v][i]);

    }
}

int temp = 0;
void Decompose(int v, int p)
{
    tin[v] = ++temp;

    if(v == grafo[p][0])
        chain[v] = chain[p];
    else
        chain[v] = v;

    for(int viz : grafo[v])
    {
        if(viz == p)
            continue;

        Decompose(viz,v);
    }
}

void update(int pos, int ini, int fim, int id, int val)
{
    if(id > fim || id < ini)
        return;

    if(ini == fim)
    {
        seg[pos] = val;
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    update(e,ini,m,id,val);
    update(d,m+1,fim,id,val);

    seg[pos] = max(seg[e],seg[d]);
}

int query(int pos, int ini, int fim, int p, int q)
{
    if(p > fim || q < ini) return 0;

    if(p <= ini && fim <= q)
        return seg[pos];

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    return max(query(e,ini,m,p,q),query(d,m+1,fim,p,q));
}

void updateHLD(int v, int val)
{
    update(1,1,N,tin[v],val);
}

int queryHLD(int a, int b)
{
    int pai = lca(a,b);

    int resp = 0;
    int cur = a;
    while(prof[cur] >= prof[pai])
    {
        int l,r;
        // cerr << "bonga\n";

        l = max(tin[pai],tin[chain[cur]]);
        r = tin[cur];
        resp = max(resp,query(1,1,N,l,r));

        if(dp[cur][0] == cur || cur == pai)
            break;

        if(prof[chain[cur]] <= prof[pai])
            cur = pai;
        else
            cur = dp[chain[cur]][0];
    }

    cur = b;
    while(prof[cur] >= prof[pai])
    {
        int l,r;

        l = max(tin[pai],tin[chain[cur]]);
        r = tin[cur];
        resp = max(resp,query(1,1,N,l,r));

        if(dp[cur][0] == cur || cur == pai)
            break;

        if(prof[chain[cur]] <= prof[pai])
            cur = pai;
        else
            cur = dp[chain[cur]][0];
    }

    return resp;
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> N >> Q;

    for(int i = 1; i <= N; i++)
        cin >> val[i];

    for(int i = 1; i < N; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }


    dfsInit(1,1);
    Decompose(1,1);
    // cerr << "bonga\n";

    for(int i = 1; i < LOG; i++)
    {
        for(int j = 1; j <= N; j++)
        {
            dp[j][i] = dp[dp[j][i-1]][i-1];
        }
    }

    for(int i = 1; i <= N; i++)
        updateHLD(i,val[i]);

    while(Q--)
    {
        int type; cin >> type;

        if(type == 1)
        {
            int v, val; cin >> v >> val;
            updateHLD(v,val);
        }
        else
        {
            int a,b; cin >> a >> b;

            cout << queryHLD(a,b) << " ";
        }
    }
    cout << "\n";
}
