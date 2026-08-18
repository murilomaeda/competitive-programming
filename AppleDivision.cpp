#include<bits/stdc++.h>
#define int long long
using namespace std;
const int INF = 1e18;

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int N; cin >> N;

    vector<int> v(N);
    for(int i = 0; i < N; i++) cin >> v[i];

    int resp = INF;
    
    for(int i = 0; i <= (1<<N) - 1; i++)
    {
        int g1 = 0, g2 = 0;
        for(int j = 0; j < N; j++)
        {
            if(i & (1 << j)) g2 += v[j];
            else g1 += v[j];
        }

        resp = min(resp,abs(g1 - g2));
    }   

    cout << resp << "\n";

}