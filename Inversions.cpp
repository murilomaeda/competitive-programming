#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MOD = 1e9 + 7;



int exp(int a, int b)
{
    if(b == 0) return 1;

    if(b%2 == 0) {int aux = exp(a,b/2); return (aux*aux)%MOD;}
    else {return (a*exp(a,b-1))%MOD;}
}

int inv(int a)
{
    return exp(a,MOD - 2);
}

int mul(int a, int b)
{
    a %= MOD;
    b %= MOD;
    return (a*b)%MOD;
}

int sum(int a, int b)
{
    a %= MOD;
    b %= MOD;
    return (a + b)%MOD;
}

int divi(int a, int b)
{
    a %= MOD;
    b %= MOD;
    return (a*inv(b))%MOD;
}


int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    string s; cin >> s;
    int N; cin >> N;
    vector<int> cnt(30);
    int dentro = 0;

    for(int i = 0; i < s.size(); i++)
    {
        for(int j = s[i] - 'a' + 1; j < 30; j++)
            dentro = sum(dentro,cnt[j]);
        cnt[s[i] - 'a']++;
    }

    int resp = 0;
    resp = mul(N,dentro);

    for(int i = 0; i < 30; i++)
    {
        int menor = 0;
        for(int j = 0; j < i; j++) menor = sum(menor,cnt[j]);
        int cur = mul(cnt[i],menor);
        cur = mul(cur,N - 1);
        cur = mul(cur,N);
        cur = divi(cur,2LL);
        resp = sum(resp,cur);
    }

    cout << resp << "\n";

}