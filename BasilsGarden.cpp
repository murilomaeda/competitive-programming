#include<bits/stdc++.h>
#define int long long
using namespace std;

bool ended(vector<int> &v)
{
    bool tudo0 = true;

    for(int i = 1; i <= v.size() - 1; i++)
        tudo0 = (tudo0&&(v[i] == 0));
    return tudo0;
}

void solve()
{
    int N; cin >> N;

    // cerr << "PENIS";

    vector<int> v(N + 2);

    for(int i = 1; i <= N; i++)
        cin >> v[i];

    int T = 0;
    int nnMeche = 0;
    for(int i = N; i >= 1; i--)
    {

        if(v[i] > v[i + 1])
            T += max(v[i + 1] + 1,v[i]- (T - v[i + 1])) - v[i + 1];
        else
            T++;

        // cerr << T << "||\n";
    }

    cout << T << "\n";
}
int32_t main()
{
    // cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
