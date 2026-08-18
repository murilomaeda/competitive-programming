#include<bits/stdc++.h>
#define int long long
using namespace std;
 
const int MOD = 998244353;

void solve()
{
    int N; cin >> N;

    vector<int> a(N + 1);
    vector<int> b(N + 1);

    for(int i = 1; i <= N; i++)
        cin >> a[i];

    for(int i = 1; i <= N; i++)
        cin >> b[i];

    int resp = 1;
    for(int i = 1; i <= N; i++)
    {
        int bonga = min(a[i],b[i]);
        if(bonga >= a[i - 1] and bonga >= b[i - 1])
        {
            resp *= 2;
            resp %= MOD;
        }
    }

    cout << resp << "\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
