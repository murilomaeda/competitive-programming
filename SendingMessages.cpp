#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int N,f,a,b; cin >> N >> f >> a >> b;

    vector<int> v(N + 1);

    for(int i = 1; i <= N; i++)
        cin >> v[i];

    for(int i = 1; i <= N; i++)
    {
        if((v[i] - v[i-1])*a < b)
            f -= a*(v[i]-v[i-1]);
        else
            f -= b;
    }

    if(f <= 0)
        cout << "No\n";
    else
        cout << "yes\n";

}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;
    while(T--)
        solve();
}
