#include<bits/stdc++.h>
using namespace std;

const int MAXN = 1e3+10;
int grid[MAXN][MAXN];
void solve()
{
    int n,k; cin >> n >> k;
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
            cin >> grid[i][j];
    }

    int cnt = 0;
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            if(grid[i][j] != grid[n - i + 1][n - j + 1]) {cnt++;}
        }
    }
    cnt /= 2;
    // cerr << cnt << "\n";
    if(cnt > k || abs(k - cnt)%2 == 1) {cout << "NO\n"; return;}
    cout << "YES\n";
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--) solve();
}
