#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MOD = 998244353;
int mul(int x, int y)
{
    x %= MOD; y %= MOD;
    return (x*y)%MOD;
}

int fact(int x, int k)
{
    if(k == 0) return 1;
    return (x*fact(x-1,k-1))%MOD;
}

int exp(int a, int b)
{
    if(b == 0) return 1;
    if(b%2 == 0) {int aux = exp(a,b/2); return mul(aux,aux);}
    else return mul(a,exp(a,b-1));
}

int inv(int a)
{
    return exp(a,MOD-2);
}
 
void solve()
{
    int N; cin >> N;
    vector<int> v(N + 1);

    int s = 0;
    for(int i = 1; i <= N; i++) {cin >> v[i]; s += v[i];}
    if(s != N) {cout << "0\n"; return;}

    int k = (N + 1)/2;
    for(int i = k + 1; i <= N; i++) if(v[i] > 0)
    {
        cout << "0\n";
        return;
    }

    // cerr << "penis\n";  

    s = 0;
    int resp = 1;
    for(int i = k; i >= 1; i--)
    {
        // cerr << s << " " << N - 2*(i - 1) << "||\n";
        if(s > N - 2*(i - 1) || N - 2*(i - 1) - s < v[i]) {cout << "0\n"; return;}
        int cima = fact(N - 2*(i - 1) - s,v[i]);
        int baixo = fact(v[i],v[i]);
        // cerr << cima << " " << baixo << "|||n";
        resp = mul(resp,mul(cima,inv(baixo)));
        s += v[i];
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
