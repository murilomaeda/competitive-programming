#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1e5 + 10;

vector<int> M,B;
int tam = 0;

bool inutil(int l1, int l2, int l3)
{
    return (B[l3] - B[l1])*(M[l1] - M[l2]) >= (B[l2] - B[l1])*(M[l1] - M[l3]);
}

void add(int m, int b)
{
    tam++;

    M.push_back(m);
    B.push_back(b);

    while(tam >= 3 && inutil(tam-3,tam-2,tam-1))
    {
        M.erase(M.end() - 2);
        B.erase(B.end() - 2);

        tam--;
    }
}

int pos = 0;
int query(int x)
{
    if(pos > tam - 1) pos = tam - 1;

    while(pos < tam && ((M[pos]*x + B[pos]) <= (M[pos + 1]*x + B[pos + 1]))) pos++;

    return M[pos]*x + B[pos];
}

void solve()
{
    int n; cin >> n;

    vector<int> dp(n + 10);
    vector<int> v(n + 10);
    vector<int> psum(n + 10);

    M.clear();
    B.clear();

    tam = 0;
    pos = 0;

    int a1, a2, a3; cin >> a1 >> a2 >> a3;

    for(int i = 1; i <= n; i++)
    {
        cin >> v[i];
        psum[i] = psum[i - 1] + v[i];
    }

    add(0,0);

    for(int i = 1; i <= n; i++)
    {
        dp[i] = query(psum[i]) + psum[i]*psum[i]*a1 + psum[i]*a2 + a3;

        int m = (-2)*a1*psum[i];
        int b = dp[i] + a1*psum[i]*psum[i] - psum[i]*a2;

        add(m,b);
    }

    // for(int i = 0; i <= n; i++) cout << dp[i] << "||\n";

    cout << dp[n] << "\n\n";

}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t; cin >> t;

    while(t--) solve();
}
