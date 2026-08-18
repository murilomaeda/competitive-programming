#include<bits/stdc++.h>
#define int long long
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
using namespace std;
 
void solve()
{
    int x,y,k; cin >> x >> y >> k;
    int resp = k;

    if(y == 1) 
    {
        cout << "-1\n";
        return;
    }
    for(int i = x; i >= 1; i--)
    {
        int quick2 = 100000;
        if(i >= quick2 and resp + ((resp-1)/(y-1))*(quick2) < ((resp-1)/(y-1) + 1)*(y-1) and resp + ((resp-1)/(y-1))*(quick2) < 1000000000000)
        {
            i -= quick2 - 1;
            resp += ((resp-1)/(y-1))*(quick2);

            continue;
        }
        int quick = 10000;
        if(i >= quick and resp + ((resp-1)/(y-1))*(quick) < ((resp-1)/(y-1) + 1)*(y-1) and resp + ((resp-1)/(y-1))*(quick) < 1000000000000)
        {
            i -= quick - 1;
            resp += ((resp-1)/(y-1))*(quick);

            continue;
        }
        int quick3 = 1000;
        if(i >= quick3 and resp + ((resp-1)/(y-1))*(quick3) < ((resp-1)/(y-1) + 1)*(y-1) and resp + ((resp-1)/(y-1))*(quick3) < 1000000000000)
        {
            i -= quick3 - 1;
            resp += ((resp-1)/(y-1))*(quick3);

            continue;
        }
        resp += (resp - 1)/(y - 1);
        cerr << (resp-1)/(y-1) << "||\n";
        if(resp > 1000000000000) 
        {
            cout << -1 << "\n";
            return;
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
