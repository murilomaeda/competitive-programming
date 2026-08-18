#include<bits/stdc++.h>
#define int long long
using namespace std;
 
void solve(int cnt)
{
    int N; cin >> N;
    vector<int> v(N + 1), esq(N + 1), dir(N + 1);
    int resp = 0;
    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
        if(i == 1) esq[i] = v[i];
        else esq[i] = min(max(esq[i-1],abs(v[i] - v[i - 1])),v[i]);
    }

    for(int i = N; i >= 1; i--)
    {
        if(i == N) dir[i] = v[i];
        else dir[i] = min(max(dir[i + 1],abs(v[i] - v[i + 1])),v[i]);
    }

    for(int i = 1; i <= N; i++) resp = max(resp,min(esq[i],dir[i]));

    cout << "Case #" << cnt << ": " << resp << "\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;
    int cnt = 1;
    while(cnt <= T)
        solve(cnt++);
}
