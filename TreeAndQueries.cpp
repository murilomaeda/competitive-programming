#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;
int val[MAXN], pai[MAXN];
vector<int> grafo[MAXN];
map<int,int> color;

void setup(int v, int p)
{
    pai[v] = p;

    for(int viz : grafo[v])
    {
        if(viz == p) continue;

        setup(viz,v);
    }
}

void dfs(int v, vector<int>& marc)
{
    marc[val[v]]++;
    for(int viz : grafo[v])
    {
        if(viz == pai[v]) continue;

        dfs(viz,marc);
    }
}
int N,M;

int query(int v, int K)
{
    vector<int> marc(N + 1);
    dfs(v,marc);
    sort(marc.begin(),marc.end(),greater<int>());

    for(int i = 0; i < marc.size();i++)
    {
        // cerr << marc[i] << " " << K << "||\n";
        if(marc[i] < K) return i;
    }
    return N;
}


int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> N >> M;

    int cnt = 0;
    for(int i = 1; i <= N; i++)
    {
        int cor; cin >> cor;

        if(color[cor] == 0)
        {
            cnt++;
            color[cor] = cnt;
        }

        val[i] = color[cor];
    }



    for(int i = 1; i < N; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    setup(1,1);

    // cerr << "bonga||\n";

    while(M--)
    {
        int vertex,k; cin >> vertex >>k;

        cout << query(vertex,k) << "\n";
    }
}
