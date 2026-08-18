#include<bits/stdc++.h>
#define int long long
using namespace std;
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    vector<int> v(N + 1);

    for(int i = 1;i <= N; i++)
    {
        cin >> v[i];
    }

    if(N <= 1000)
    {
        int resp = 0;
        for(int i = 1; i <= N; i++)
        {
            // cerr << v[i] << "||\n";
            if(v[i] == 0) continue;

            int dif = -v[i];
            resp += abs(v[i]);
            for(int j = 1; j + i - 1 <= N; j++)
            {
                v[i + j - 1] += dif*j;
            }
        }

        cout << resp;
        return 0;
    }

    int change1 = 0, change2 = 0;
    int pos1 = 0, pos2 = 0, neg1 = 0, neg2 = 0;

    for(int i = 1; i <= N; i++)
    {
        int cur1 = v[i] + change1 + pos1 - neg1;
        int cur2 = v[i] + change2 + pos2 - neg2;

        change1 = i - v[i];
        if(i - cur1 > 0) pos1 += abs(i - cur1);
        if(i - cur1 < 0) neg1 += abs(i - cur1);

        change2 = -i - v[i];
        if(-i - cur2 > 0) pos2 += abs(-i - cur2);
        if(-i -cur2 < 0) neg2 += abs(-i - cur2);

        // cerr << cur1 << " " << change1 << " " << pos1 << " " << neg1 << "||\n";
    }

    bool zero = true;
    for(int i = 1; i <= N; i++)
        if(v[i] != 0) zero = false;

    int aux = min(pos1 + neg1,pos2 + neg2);
    // cerr << aux << "||\n";
    if(zero)
        cout << 0;
    else
        cout << aux + 1;
}
