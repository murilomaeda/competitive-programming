#include<bits/stdc++.h>
#define int long long
using namespace std;
 
void solve()
{
    int N,M; cin >> N >> M;

    vector<int> a(N + 2), b(M + 2);

    for(int i = 1; i <= N; i++)
    {
        cin >> a[i];
    }

    for(int i = 1; i <= M; i++)
        cin >> b[i];

    int ra = 0;

    for(int i = 1; i <= N; i++)
    {
        ra += a[i] - (a[i + 1] - 1);
    }

    int rb = 0;

    for(int i = 1; i <= M; i++)
    {
        rb += b[i] - (b[i + 1] - 1);
    }

    // cerr << ra << " " << rb << "||\n";

    if(ra >= rb) cout << "1\n";
    else cout << "2\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
