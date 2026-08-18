#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e5 + 10;
const int MOD = 1e9 + 7;
int h[MAXN], w[MAXN], psum[MAXN];

// int marc[MAXN];

int power(int x, int exp)
{
    if(exp == 1) return x%MOD;

    if(exp%2 == 0)
    {
        int binga = power(x,exp/2LL);
        return (binga*binga)%MOD;
    }
    else
    {
        return (power(x,exp-1LL)*x)%MOD;
    }
}

int inv(int x)
{
    return power(x,MOD - 2);
}
int N;
int ax = inv(2LL);
int calc(int hmax, int ini)
{
    int resp = 0;
    // int ax = inv(2);
    resp = ((psum[N] - psum[ini - 1])*(psum[N] - psum[ini - 1] + 1))%MOD;
    // resp -= (psum[ini - 1]*(psum[ini - 1] + 1))%MOD; resp %= MOD;
    resp *= ax; resp %= MOD;
    // resp *= h[1]; resp %= MOD;
    // cerr << psum[N]*(psum[N] + 1) << " " << resp  << "||\n";
    resp *= ((hmax)*(hmax + 1))%MOD; resp %= MOD;
    resp *= ax; resp %= MOD;
    return resp;
}
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> N;

    for(int i = 1; i <= N; i++)
    {
        cin >> h[i];
    }

    for(int i = 1; i <= N; i++)
    {
        cin >> w[i];
        psum[i] = psum[i - 1] + w[i];
        psum[i] %= MOD;
    }

    int resp = 0;
    // int outro = 0;
    for(int i = 1; i <= N; i++)
    {

        int aux = calc(h[i],i) - calc(h[i - 1],i);
        aux = (aux < 0) ? (MOD + aux) : aux;
        resp += aux; resp %= MOD;

         // cerr << i << " " << (calc(h[i],i)%MOD - calc(h[i - 1],i)%MOD) << " " << ((calc(h[i],i) - calc(h[i - 1],i))%MOD) << "||\n";
         // cerr << calc(h[i],h[i - 1], i) << "||\n";
         // resp -= calc(h[i - 1],i);
         // resp %= MOD;
    }

    cout << resp << "\n";
}
