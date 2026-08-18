#include<bits/stdc++.h>
#define int long long
using namespace std;

map<int,int> marc;

void solve()
{
    int N; cin >> N;

    marc.clear();

    vector<int> v(N + 1);

    for(int i = 1; i <= N; i++)
        cin >> v[i];

    int cur = 0;
    bool dah = false;
    for(int i = 1; i <= N; i++)
    {
        cur += (i % 2 == 1) ? (v[i]) : (-v[i]);
        if(marc[cur] != 0) dah = true;
        else marc[cur] = 1;
    }

    if(marc[0] == 1) dah = true;

    if(dah) cout << "YES\n";
    else cout << "NO\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
