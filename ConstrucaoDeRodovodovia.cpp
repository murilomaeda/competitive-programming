#include<bits/stdc++.h>
using namespace std;
const int MAXN = 3e5 + 10;

// map<int,bool> rev[MAXN];
vector<int> grafo[MAXN];
map<int,bool> marc[MAXN];
bool marc2[MAXN];

// map<int,int> ban[MAXN];

pair<int,int> resp;
map<int,bool> m[MAXN];

bool deu = false;
void dfs(int v, int p)
{
    if(deu) return;

    // if(marc2[v]) return;
    // cerr << p << " " << v << "||\n";
    // if(id != -1) grafo[p][id] = -1;
    for(int i = 0; i < grafo[v].size(); i++)
    {
        int viz = grafo[v][i];

        if(marc[p][viz]) continue;

        marc[p][viz] = true;

        if(m[p][viz]) {dfs(viz,v);}
        else {resp = {p,viz}; deu = true; return;}
        // dfs(viz,v,i);
    }

    marc2[v] = 1;
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,k; cin >> n >> k;

    for(int i = 0; i < k; i++)
    {
        int a,b; cin >> a >> b;
        grafo[a].push_back(b);
        m[a][b] = true;
    }

    for(int i = 1; i <= n; i++) m[i][i] = true;

    resp = {-1,-1};
    for(int i = 1; i <= n; i++)
    {
        // m[i][i] = true;
        // cerr << m[2][2];
        if(deu) break;
        if(!marc2[i]) dfs(i,i);
    }

    if(resp.first == -1) cout << "-1";
    else cout << resp.first << " " << resp.second;
}
