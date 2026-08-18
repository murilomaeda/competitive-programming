#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1e6 + 10;

int v[MAXN];
int calc(int id, int resto)
{
    int resp = 0;
    resp += ((resto+1)/2)*v[id-1];
    resp += (resto/2)*v[id];
    return resp;
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int N,T; cin >> N >> T;

    int resp = 0, cur = 0;
    for(int i = 1; i <= N && i <= T + 1; i++)
    {
        cin >> v[i];
        cur += v[i];
        resp = max(resp,cur + calc(i,T - (i - 1)));
    }
    cout << resp;
}
