#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int N,M; cin >> N >> M;

    vector<int> a(N + 1), b(M + 10);
    vector<int> pref(M + 10), suf(M + 10);

    for(int i = 1; i <= N; i++)
        cin >> a[i];
    for(int i = 1; i <= M; i++)
        cin >> b[i];

    sort(a.begin() + 1, a.end());
    sort(b.begin() + 1, b.end(), greater<int>());

    for(int i = 1; i <= N; i++)
    {
        pref[i] = pref[i - 1] + abs(a[i] - b[i]);
        // cerr << a[i] << " " << b[i] << "||\n";
    }
    for(int i = 1; i <= N; i++)
        suf[M - i + 1] = suf[M - i + 2] + abs(a[N - i + 1] - b[M - i + 1]);

    int resp = 0;

    for(int i = 0; i <= N; i++)
    {

        resp = max(resp,pref[i] + suf[i + M - N + 1]);
        // cerr << pref[i] << " " << suf[i + M - N + 1] << "||\n";
    }


    cout << resp << "\n";

}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
