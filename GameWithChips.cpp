#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m,k; cin >> n >> m >> k;

    for(int i = 0; i < k; i++)
    {
        int a,b; cin >> a >> b;
    }

    for(int i = 0; i < k; i++)
    {
        int x,y; cin >> x >> y;
    }

    int ans = m*n + n + m - 3;
    cout << ans << "\n";

    for(int i = 0; i < m-1; i++) cout << "L";
    for(int i = 0; i < n-1; i++) cout << "U";

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m-1; j++)
        {
            if(i%2 == 0) cout << "R";
            else cout << "L";
        }
        if(i < n-1) cout << "D";

    }
}
