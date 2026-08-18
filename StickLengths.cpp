#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;

const int MAXN = 2e5 + 10;
int v[MAXN];


int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;

    for(int i = 0; i < n; i++)
        cin >> v[i];

    sort(v, v + n);

    int cost = 0;

    for(int i = 0; i < n; i++)
        cost += v[i] - v[0];

    int resp = INF;
    for(int i = 1; i < n; i++)
    {
        int dif = v[i] - v[i-1];

        cost -= ((n - 1) - i + 1)*dif;
        cost += (i)*dif;

        // cerr << cost << "||\n";

        resp = min(resp,cost);
    }

    if(n == 1) resp = 0;
    cout << resp;
}
