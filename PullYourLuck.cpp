#include<bits/stdc++.h>
#define int long long
using namespace std;
 
void solve()
{
    int N,X,P; cin >> N >> X >> P;

    for(int i = 1; i <= min(2*N,P); i++)
    {
        if((i*(i + 1LL)/2LL)%N == (N - X)%N) 
        {
            cout << "Yes\n";
            return;
        }
    }
    cout << "No\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
