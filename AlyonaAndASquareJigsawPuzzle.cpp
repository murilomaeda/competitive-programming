#include<bits/stdc++.h>
using namespace std;

void solve()
{
    int N; cin >> N;

    // vector<int> v(N + 1);

    int layer = 1;
    int layerSz = 1;
    int cnt = 0;
    for(int i = 1; i <= N; i++)
    {
        int x; cin >> x;

        while(x >= layerSz)
        {
            x -= layerSz;
            layer++;
            layerSz = ((layer - 1)*2 + 1)*4 - 4;
        }

        if(x == 0)
            cnt++;
        else
        {
            layerSz -= x;
        }
    }
    cout << cnt << "\n";

}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
    {
        solve();
    }
}
