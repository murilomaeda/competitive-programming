#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int N,K; cin >> N >> K;

    vector<int> a(N + 1);
    int sum = 0;
    int maior = 0;
    for(int i = 1; i <= N; i++)
    {
        cin >> a[i];
        maior = max(maior,a[i]);
        sum += a[i];
    }

    int resp = 1;
    for(int i = 2; i <= N; i++)
    {
        // cerr << resp << "||\n";
        int novo = ((sum + K)/i)*i;
        if(novo == 0 || novo < sum) continue;
        if(novo/i >= maior) resp = i;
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
