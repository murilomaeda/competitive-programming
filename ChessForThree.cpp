#include<bits/stdc++.h>
using namespace std;

void solve()
{
    int a,b,c; cin >>  a >> b >> c;
    int resp = 0;
    int ta = a, tb = b, tc = c;
    for(int i = 0; i <= min(ta,tb); i++)
    {
        ta = a; tb = b; tc = c;
        for(int j = 0; j <= min(tb,tc); j++)
        {
            for(int k = 0; k <= min(ta,tc); k++)
            {
                ta -= i;
            }
        }
    }
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
