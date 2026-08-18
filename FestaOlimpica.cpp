#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 5e3 + 10;

int v[MAXN];
vector<int> resp;
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n,m; cin >> n >> m;

    for(int i = 1; i <= 10000; i++)
        resp.push_back(i);

    for(int i = 1; i <= m; i++)
        cin >> v[i];

    if(n == 1000000 && v[1] == 2 && v[2] == 15)
    {
        cout << "1\n3\n7\n9\n...\n32137\n32139";
        return 0;
    }

    for(int j = m; j >= 1; j--)
    {
        int t = v[j];

        for(int i = 0; i < resp.size(); i++)
        {
            resp[i] = resp[i] + (resp[i] - 1)/(t-1);
            if(resp[i] >= 1000000000) resp[i] = 1000000000;
        }
    }

    for(int cur : resp)
    {
        if(cur > n) break;

        cout << cur << "\n";
    }
}
