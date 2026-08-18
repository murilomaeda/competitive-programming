#include<bits/stdc++.h>
#define int long long
const int ROOT = 1e5 + 10;
using namespace std;
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    bool dah = false;
    for(int i = 2; i <= ROOT; i++)
        if(n%i == 0 && i != n) dah = true;
    if(dah) cout << "S";
    else cout << "N";
}
