#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2e5 + 10;
const int LOG = 25;

struct node
{
    int pref, suf, mxsub;
    int mpref,msuf,mnsub;
    int sum;

    node(int a = 0, int b = 0, int c = 0, int d = 0, int e = 0, int f = 0, int g = 0) : pref(a), suf(b), mxsub(c), mpref(d), msuf(e), mnsub(f), sum(g) { }

    node operator+(node outro)
    {
        node resp;

        resp.sum = sum + outro.sum;

        resp.pref = max(pref, sum + outro.pref);
        resp.suf = max(outro.suf, outro.sum + suf);
        resp.mxsub = max(mxsub, max(outro.mxsub, suf + outro.pref));

        resp.mpref = min(mpref, sum + outro.mpref);
        resp.msuf = min(outro.msuf, outro.sum + msuf);
        resp.mnsub = min(mnsub, min(outro.mnsub, msuf + outro.mpref));

        return resp;
    }
};


int dp[MAXN][LOG + 1];
node grafo[MAXN][LOG + 1];
int v[MAXN], prof[MAXN];

pair<int,int> query(int u, int v)
{

    if(prof[u] < prof[v]) swap(u,v);

    int dif = prof[u] - prof[v];

    node uresp, vresp;

    for(int i = 0; i <= LOG; i++)
    {
        if(dif & (1 << i))
        {
            uresp = uresp + grafo[u][i];

            u = dp[u][i];
        }
    }

    if(u == v) {uresp = uresp + grafo[u][0]; return {uresp.mnsub, uresp.mxsub};}

    for(int i = LOG; i >= 1; i--)
    {
        if(dp[u][i] != dp[v][i])
        {

            uresp = uresp + grafo[u][i];
            vresp = vresp + grafo[v][i];

            u = dp[u][i];
            v = dp[v][i];
        }
    }


    uresp = uresp + grafo[u][1];
    vresp = vresp + grafo[v][0];

    swap(vresp.pref, vresp.suf);
    swap(vresp.mpref, vresp.msuf);

    node resp = uresp + vresp;

    return {resp.mnsub, resp.mxsub};
}

void solve()
{
    int n; cin >> n;
    int cur = 1;

    prof[1] = 0;

    grafo[1][0] = node(1,1,1,0,0,0,1);
    dp[1][0] = 0;
    for(int i = 1; i <= LOG; i++)
    {
        int aux = dp[1][i-1];
        dp[1][i] = dp[aux][i-1];


        grafo[1][i] = grafo[1][i-1] + grafo[aux][i-1];
    }

    for(int i = 1; i <= n; i++)
    {
        char type; cin >> type;

        if(type == '+')
        {
            cur++;
            cin >> dp[cur][0] >> v[cur];
            prof[cur] = prof[dp[cur][0]] + 1;

            int mx = max(v[cur],0);
            int mn = min(v[cur],0);

            grafo[cur][0] = node(mx,mx,mx,mn,mn,mn,v[cur]);

            for(int i = 1; i <= LOG; i++)
            {
                int aux = dp[cur][i-1];
                dp[cur][i] = dp[aux][i-1];


                grafo[cur][i] = grafo[cur][i-1] + grafo[aux][i-1];
            }

        }
        else
        {
            int u,v,k; cin >> u >> v >> k;

            auto lim = query(u,v);

            if(lim.first <= k && k <= lim.second) cout << "YES\n";
            else cout << "NO\n";
        }
    }

    for(int i = 0; i <= n; i++)
    {
        for(int j = 0; j <= LOG; j++)
        {
            grafo[i][j] = node(0,0,0,0,0,0,0);
            dp[i][j] = 0;
        }
        v[i] = 0;
        prof[i] = 0;
    }
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t; cin >> t;

    while(t--) solve();
}
