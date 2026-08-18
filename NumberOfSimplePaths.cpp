#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 2e5 + 10;

int pai[MAXN], paiCiclo[MAXN], idCiclo[MAXN], sz[MAXN], marc[MAXN], grau[MAXN];
vector<int> grafo[MAXN];


void acheiCiclo(int v)
{
    int cur = v;
    while(!marc[cur])
    {
        marc[cur] = 1;
        paiCiclo[cur] = cur;
        for(int viz : grafo[cur]) if(!marc[viz])
            cur = viz;
    }
}

void lenhadora(int N)
{
    queue<int> q;
    stack<int> proc;

    for(int i = 1; i <= N; i++)
    {
        if(grau[i] == 1) q.push(i);
    }

    while(!q.empty())
    {
        int cur = q.front();
        q.pop();
        marc[cur] = 1;
        proc.push(cur);
        for(int viz : grafo[cur])
        {
            grau[viz]--;

            if(marc[viz] == 0)
            {
                pai[cur] = viz;
                if(grau[viz] == 1)
                    q.push(viz);
            }
        }
    }

    for(int i = 1; i <= N; i++)
        if(!marc[i]) acheiCiclo(i);

    while(!proc.empty())
    {
        int cur = proc.top();
        proc.pop();
        paiCiclo[cur] = paiCiclo[pai[cur]];
        sz[paiCiclo[cur]]++;
        // cerr << cur << " " << paiCiclo[cur] << "||\n";
    }
}

void solve()
{
    int N; cin >> N;

    for(int i = 1; i <= N; i++)
    {
        sz[i] = 0;
        marc[i] = 0;
        pai[i] = 0;
        paiCiclo[i] = 0;
        grafo[i].clear();
        grau[i] = 0;
    }

    for(int i = 1; i <= N; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        grafo[b].push_back(a);

        grau[a]++;
        grau[b]++;
    }

    lenhadora(N);

    int resp = 0;
    queue<int> aux;
    int sum = 0;
    for(int i = 1; i <= N; i++)
    {
        if(paiCiclo[i] == i)
        {
            if(sz[i] > 0)
            {
                resp += ((sz[i] + 1)*sz[i])/2;
                aux.push(sz[i]);
                sum += sz[i];
            }
        }
    }

    for(int i = 1; i <= N; i++)
    {
        if(paiCiclo[i] == i)
        {
            resp += (N - 1 - sum);
            resp += 2*(sum - sz[i]);
        }
    }

    while(!aux.empty())
    {
        int cur = aux.front();
        aux.pop();
        sum -= cur;
        resp += 2*cur*sum;

        // cerr << resp << " " << cur << " " << sum << "||\n";
    }

    cout << resp << "\n";
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
