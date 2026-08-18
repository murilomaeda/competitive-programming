#include<bits/stdc++.h>
#define INF 0x3f3f3f3f3f3f3f3f
#define int long long
using namespace std;
const int MAXN = 2e5 + 10;
int n,m,s,t,d;

vector<int> grafo[MAXN], weight[MAXN];
int order[MAXN], rev[MAXN], resp[MAXN], dist[MAXN];
int mndist;
//order -> dado um peso qual eh a aresta
//rev -> dada uma aresta diz o peso
void dj(int mx)
{
    set<pair<int,int>> st;
    for(int i = 1; i <= n; i++)
        dist[i] = INF;

    dist[s] = 0;
    st.insert({dist[s],s});

    while(!st.empty())
    {
        int cur = st.begin()->second;
        st.erase(st.begin());

        for(int i = 0; i < grafo[cur].size(); i++)
        {
            int viz = grafo[cur][i];
            int w = weight[cur][i];

            if(w > mx) continue;

            if(dist[viz] > dist[cur] + w)
            {
                st.erase({dist[viz],viz});
                dist[viz] = dist[cur] + w;
                st.insert({dist[viz],viz});
            }
        }
    }
}

int bsearch()
{
    int ini = 1, fim = m;

    while(ini < fim)
    {
        int mid = (ini + fim)>>1;

        dj(mid);
        if(dist[t] <= d)
            fim = mid;
        else
            ini = mid + 1;
    }
    return ini;
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> n >> m >> s >> t >> d;

    for(int i = 1; i <= m; i++)
    {
        cin >> order[i];
        rev[order[i]] = i;
    }

    for(int i = 1; i <= m; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);

        weight[a].push_back(rev[i]);
        weight[b].push_back(rev[i]);
    }


    dj(INF);
    mndist = dist[t];


    if(mndist > d)
    {
        cout << "NO\n";
        exit(0);
    }

    int lim = bsearch();

    for(int i = 1; i < lim; i++) resp[order[i]] = i;
    resp[order[lim]] = d - mndist + lim;
    for(int i = lim + 1; i <= m; i++) resp[order[i]] = d + i - lim;

    cout << "YES\n";
    for(int i = 1; i <= m; i++)
        cout << resp[i] << " ";
}
