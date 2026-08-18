#include<bits/stdc++.h>
#define int long long
using namespace std;
 
void solve()
{
    int N; cin >> N;
    vector<vector<int>> v(N + 1), suf(N + 1);
    int cnt = N;
    vector<int> valid(N + 1);
    for(int i = 1; i <= N; i++)
    {
        v[i].reserve(N + 1);
        for(int j = 1; j <= N; j++) cin >> v[i][j];
        valid[i] = 1;
    }


    vector<int> marc(N + 1);
    marc[0] = N;
    for(int i = 1; i <= N; i++)
    {
        for(int j = N; j >= 1; j--)
        {
            if(v[i][j] != 1) break;
            marc[N - j + 1]++;
        }
    }

    int resp = 0;
    for(int i = 0; i <= N; i++)
    {

        bool dah = true;
        for(int j = i; j >= 0; j--)
        {
            if(marc[j] < (i - j) + 1) dah = false;
        }

        if(dah) resp = i + 1;
    }
    cout << resp << "\n";

}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
