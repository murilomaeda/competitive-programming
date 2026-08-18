#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n, s; cin >> n >> s;

    int lrow = s - (n-1);
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            if(j == n) cout << lrow << "\n";
            else cout << 1 << " ";
        }
    }
}
