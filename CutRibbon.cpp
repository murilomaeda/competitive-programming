#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,a,b,c; cin >> n >> a >> b >> c;

    int mx = 0;
    for(int qt = 0; qt*a <= n; qt++)
    {
        for(int qt2 = 0; qt2*b <= (n - qt*a); qt2++)
        {
            if((n - qt2*b - qt*a)%c != 0) continue;

            mx = max(mx,qt2 + qt + (n - qt2*b - qt*a)/c);
        }
    }
    cout << mx;
}
