#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 2e5 + 10;

int v[MAXN];

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N,M; cin >> N >> M;

    for(int i = 1; i <= N; i++)
        cin >> v[i];

    int resp = 0, ant = 0;

    for(int i = 1; i <= N; i++)
    {
        ant += v[i]*v[i];
        ant %= M;
        resp += ant;
    }

    cout << resp << "\n";
}
