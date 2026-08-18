#include<bits/stdc++.h>
using namespace std;

void solve()
{
    int N; cin >> N;

    vector<int> v(N + 1);
    vector<pair<int,int>> viz(N + 1);
    vector<vector<int>> marc(N + 1);
    vector<int> proc(N + 1);
    int mx = 0;
    set<int> ativo;

    viz[1].first = 1;
    viz[N].second = N;
    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
        mx = max(mx,v[i]);
        ativo.insert(i);

        marc[v[i]].push_back(i);
        viz[i].first = i - 1;
        viz[i - 1].second = i;
    }

    bool dah = true;
    while(mx > 0 && ativo.size() > 1)
    {
        int erased = 0;
        bool entrou = false;
        while(erased < marc[mx].size())
        {
            entrou = false;
            for(int cur : marc[mx])
            {
                if(proc[cur]) continue;
                if(v[viz[cur].first] == mx - 1 || v[viz[cur].second] == mx - 1)
                {
                    entrou = true;
                    erased++;
                    proc[cur] = true;
                    ativo.erase(cur);

                    viz[viz[cur].first].second = viz[cur].second;
                    viz[viz[cur].second].first = viz[cur].first;
                }
            }
            if(!entrou)
                break;
        }

        mx--;

        if(!entrou || marc[mx].size() == 0)
        {
            dah = false;
            break;
        }
    }

    if(ativo.size() > 1 || mx != 0)
        dah = false;

    if(dah)
        cout << "YES\n";
    else
        cout << "NO\n";
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
