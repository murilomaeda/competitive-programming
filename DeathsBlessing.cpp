#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int N; cin >> N;

    vector<int> a(N + 1);
    vector<int> b(N + 1);

    for(int i = 1; i <= N; i++)
        cin >> a[i];

    for(int i = 1; i <= N; i++)
        cin >> b[i];

    int cur = 0;
    int ini = 1, fim = N;

    while(ini <= fim)
    {
        if(b[ini] < b[fim])
        {
            cur += a[ini];
            a[ini + 1] += b[ini];
            ini++;
        }
        else
        {
            cur += a[fim];
            a[fim - 1] += b[fim];
            fim--;
        }
    }

    cout << cur << "\n";
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
