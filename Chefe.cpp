#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 5e2 + 10;
int cargo[MAXN];
int age[MAXN];
vector<int> pai[MAXN];
bool marc[MAXN];

int search(int v, int mn)
{
    //int cur = cargo[v];
    // cerr << cur << "uga\n";
    // cerr << v << " " << age[v] << "||\n";
    marc[v] = true;
    mn = min(mn,age[v]);

    for(int x: pai[v]) if(!marc[x]) mn = min(mn,search(x,INF));

    return mn;
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m,q; cin >> n >> m >> q;

    for(int i = 1; i <= n; i++) {cin >> age[i]; cargo[i] = i;}
    for(int i = 0; i < m; i++)
    {
        int a,b; cin >> a >> b;
        pai[b].push_back(a);
    }

    for(int i = 0; i < q; i++)
    {
        char type; cin >> type;
        if(type == 'P')
        {
            int id; cin >> id;
            int cur = cargo[id];
            int resp = INF;
            for(int x : pai[cur])
                resp = min(resp,search(x,INF));
            if(resp == INF) cout << "*\n";
            else cout << resp << "\n";
            for(int k = 1; k <= n; k++) marc[k] = false;
        }
        else
        {
            int a,b; cin >> a >> b;

            int tmpa = cargo[a];
            int tmpb = cargo[b];
            int aget = age[tmpa];

            cargo[b] = tmpa;
            cargo[a] = tmpb;

            age[tmpa] = age[tmpb];
            age[tmpb] = aget;
        }
    }

}
