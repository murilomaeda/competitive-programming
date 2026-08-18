#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;

int resp[MAXN],sub[MAXN], pai[MAXN];
vector<int> grafo[MAXN];

void dfs(int v, int p)
{
    resp[v] = resp[p] + 1;
    sub[v] = 1;
    pai[v] = p;

    for(int viz : grafo[v])
    {
        if(viz == p)
            continue;

        dfs(viz,v);

        sub[v] += sub[viz];
    }
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    for(int i = 1; i < N; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }

    dfs(1,1);

    // resp[i] = 0;

    cout << "P ";

    for(int i = 2; i <= N; i++)
    {
        if(resp[i] == 2) cout << "F ";
        else
        {
            if((N - sub[pai[i]])%2 == 0)
                cout << "F ";
            else
                cout << "P ";
        }
    }
}
