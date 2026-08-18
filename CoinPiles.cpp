#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int a,b; cin >> a >> b;

    bool dah = false;
    if(((2*a - b)%3 == 0 && (2*a - b) >= 0) && ((2*b - a)%3 == 0 && (2*b - a) >= 0)) dah = true;
    swap(a,b);
    if(((2*a - b)%3 == 0 && (2*a - b) >= 0) && ((2*b - a)%3 == 0 && (2*b - a) >= 0)) dah = true;

    if(dah) cout << "YES\n";
    else cout << "NO\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t; cin >> t;
    while(t--) solve();
}
