#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1e5 + 10;

int v[MAXN], sum[MAXN];

int32_t main()
{
    int N,M,W; cin >> N >> M >> W;

    for(int i = 1; i <= N; i++)
        cin >> v[i];

    int l = 0, r = 1e9 + M;

    while(l < r)
    {
        // cerr << l << " " << r << "||\n";
        int m = (l + r + 1)/2;

        for(int i = 1; i <= N; i++)
            sum[i] = 0;

        int cur = 0;
        int dias = 0;
        for(int i = 1; i <= N; i++)
        {
            cur += sum[i];
            if(v[i] + cur < m)
            {   
                int dif = m - (v[i] + cur);
                dias += dif;
                cur += dif;
                if(i + W <= N) sum[i + W] -= dif;
            }
        }

        if(dias <= M) l = m;
        else r = m - 1;  
    }

    cout << r << "\n";


}