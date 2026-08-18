#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 2e5 + 10;

int v[MAXN];
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n,x; cin >> n >> x;

    for(int i = 0; i < n; i++)
        cin >> v[i];

    int ini = 0, fim = 1;
    int sum = v[0];
    int cnt = 0;

    if(sum == x) cnt++;

    while(ini <= fim && fim < n)
    {

        while(sum + v[fim] > x)
        {
            sum -= v[ini];
            ini++;
        }

        sum += v[fim];
        if(sum == x) cnt++;

        fim++;
    }

    cout << cnt;
}
