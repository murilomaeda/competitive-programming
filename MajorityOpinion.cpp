#include<bits/stdc++.h>
using namespace std;

void solve()
{
    int N; cin >> N;
    vector<int> v(N + 1);

    vector<int> dist(N + 1);
    vector<int> last(N + 1);
    for(int i = 1; i <= N; i++)
    {
        dist[i] = N + 1;
        last[i] = -N;
    }

    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
        dist[v[i]] = min(dist[v[i]],i - last[v[i]]);
        last[v[i]] = i;
    }

    int cnt = 0;
    vector<int> resp;
    for(int i = 1; i <= N; i++)
    {
        if(dist[i] <= 2)
        {
            resp.push_back(i);
            cnt++;
        }
    }

    for(int i = 0; i < resp.size(); i++)
    {
        cout << resp[i];
        if(i != resp.size() - 1)
            cout << " ";
    }

    if(!cnt)
        cout << "-1";
    cout << "\n";
}
int main()
{
    int T; cin >> T;

    while(T--)
    {
        solve();
    }
}
