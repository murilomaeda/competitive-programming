#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 2e5 + 10;

map<int,int> marc;
int v[MAXN], psum[MAXN];

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n,x; cin >> n >> x;

    for(int i = 1; i <= n; i++)
        cin >> v[i];

    int cnt = 0;
    marc[0] = 1;
    for(int i = 1; i <= n; i++)
    {
        psum[i] = psum[i - 1] + v[i];

        int dif = psum[i] - x;
        cnt += marc[dif];

        marc[psum[i]]++;
    }

    cout << cnt;

}
