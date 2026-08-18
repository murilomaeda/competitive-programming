#include<bits/stdc++.h>
#define int long long
using namespace std;
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,M; cin >> N >> M;

    vector<int> cow(N + 1), candy(M + 1);
    int mx = 0;

    for(int i = 1; i <= N; i++)
        cin >> cow[i];

    for(int i = 1; i <= M; i++)
    {
        cin >> candy[i];
        mx = max(mx,candy[i]);
    }

    int extra = 0LL;
    for(int i = 1; i <= M; i++)
    {
        int alt = 0;
        if(cow[1] >= mx)
        {
            extra += candy[i];
            continue;
        }

        for(int j = 1; j <= N; j++)
        {
            if(cow[j] >= candy[i])
            {
                cow[j] += candy[i] - alt;
                break;
            }
            int aux = cow[j];
            cow[j] += max(0LL,cow[j] - alt);
            alt = max(alt,aux);
        }
    }

    cow[1] += extra;

    for(int i = 1; i <= N; i++)
        cout << cow[i] << "\n";


}
