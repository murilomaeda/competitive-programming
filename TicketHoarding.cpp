#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int N,M,K; cin >> N >> M >> K;

    vector<int> v(N + 1);
    vector<pair<int,int>> order;
    vector<int> marc(N + 1);
    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
        order.push_back({v[i],i});
    }

    sort(order.begin(),order.end());

    int comprar = K;
    int resp = 0;
    for(auto [val,id] : order)
    {
        if(comprar >= M)
        {
            comprar -= M;
            marc[id] = M;
            resp += M*val;
        }
        else
        {
            marc[id] = comprar;
            resp += comprar*val;
            comprar = 0;
        }
    }

    int adicional = 0;
    for(int i = 1; i <= N; i++)
    {
        resp += marc[i]*adicional;
        adicional += marc[i];
    }

    cout <<  resp << "\n";
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--) solve();
}
