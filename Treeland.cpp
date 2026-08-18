#include<bits/stdc++.h>
using namespace std;

void solve()
{
    int N; cin >> N;

    vector<pair<int,int>> resp;
    vector<vector<int>>v(N + 1);
    vector<int> marc(N + 1);
    for(int i = 1; i <= N; i++)
    {
        for(int j = 1; j <= N; j++)
        {
            int aux; cin >> aux;
            v[i].push_back(aux);
        }
    }

    int id = N - 1;

    while(id > 0)
    {
        int folha = v[1][id];
        marc[folha] = 1;
        for(int i = 1; i < N; i++)
        {
            if(!marc[v[folha][i]])
            {
                resp.push_back({folha,v[folha][i]});
                break;
            }
        }
        id--;
    }

    for(int i = 0; i < resp.size(); i++)
    {
        cout << resp[i].first << " " << resp[i].second << "\n";
    }
    cout << "\n";

}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;
    while(T--)
        solve();
}
