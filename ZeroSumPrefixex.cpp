#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
#define int long long
using namespace std;

void solve()
{
    int N; cin >> N;

    vector<int> v(N + 1), psum(N + 1);
    int ini = N + 1;
    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
        psum[i] = psum[i - 1] + v[i];
        ini = (v[i] == 0) ? min(ini,i) : ini;
    }

    map<int,int> cnt;
    int cur = 0, entre = 0;
    multiset<pair<int,int>> igual;
    for(int i = N; i >= ini; i--)
    {
        igual.erase({cnt[psum[i]],psum[i]});
        cnt[psum[i]]++;
        igual.insert({cnt[psum[i]],psum[i]});

        if(v[i] == 0)
        {
            int apareceMais = (*(--igual.end())).second;
            cur += cnt[apareceMais];
            cnt.clear();
            igual.clear();
        }
    }

    int resp = 0;

    for(int i = 1; i < ini; i++)
        resp += (psum[i] == 0);
    resp += cur;

    cout << resp << "\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
