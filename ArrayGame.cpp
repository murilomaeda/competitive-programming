#include<bits/stdc++.h>
#define int long long
using namespace std;

int solve()
{
    int N,K; cin >> N >> K;
    vector<int> dif, v(N + 1);
    if(K >= 3) return 0;

    for(int i = 1; i <= N; i++)
        cin >> v[i];
    sort(v.begin(),v.end());

    if(K == 0) return v[1];

    for(int i = 1; i <= N; i++)
    {
        for(int j = i + 1; j <= N; j++)
            dif.push_back(v[j] - v[i]);
    }

    sort(dif.begin(),dif.end());

    int resp = min(v[1],dif[0]);
    if(K == 1) return resp;


    for(int cur : dif)
    {
        cerr << cur << "||\n";
        for(int i = 1; i <= N; i++)
        {
            int outro = v[i];
            resp = min(resp,abs(cur-outro));
        }
    }

    return resp;
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;
    while(T--)
        cout << solve() << "\n";
}
