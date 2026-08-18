#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e5 + 10;
vector<int> grafo[MAXN];
int inGrau[MAXN];

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N, M; cin >> N >> M;

    for(int i = 1; i <= M; i++)
    {
        int a,b; cin >> a >> b;

        grafo[a].push_back(b);
        inGrau[b]++;
    }

    //Só vão ter vértices de inGrau 0
    //Pode queue ou stack, tanto faz
    queue<int> q;

    for(int i = 1; i <= N; i++)
    {
        if(inGrau[i] == 0) q.push(i);
    }

    vector<int> resp;
    while(!q.empty())
    {
        int cur = q.front(); q.pop();
        resp.push_back(cur);

        for(int viz : grafo[cur])
        {
            inGrau[viz]--;

            if(inGrau[viz] == 0)
                q.push(viz);
        }
    }

    for(int x : resp)
        cout << x << " "; 
}