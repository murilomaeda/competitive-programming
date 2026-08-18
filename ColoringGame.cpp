#include<bits/stdc++.h>
#define int long long
using namespace std;
 
void solve()
{
    int v[4];
    for(int i = 0; i < 4; i++)
    {
        cin >> v[i];
    }

    int resp = 0;
    for(int i = 0; i < 4; i++)
        if(v[i] > v[0])
            resp++;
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
