#include<bits/stdc++.h>
#define int long long
using namespace std;

int neq(string a, string b)
{
    int cur = 0;
    int resp = 0;
    for(int i = 0; i < a.size(); i++)
    {
        if(a[i] == b[i]) cur++;
        else
        {
            resp += (cur*(cur-1))/2;
            resp += cur;
            cur = 0;
        }
    }
    resp += (cur*(cur - 1))/2;
    resp += cur;
    return resp;
}
 
void solve()
{
    int N,K; cin >> N >> K;

    string a,b; cin >> a >> b;

    map<char,int> rev;
    int cnt = 0;

    for(int i = 0; i < a.size(); i++)
    {
        if(rev.find(a[i]) == rev.end()) 
        {
            rev[a[i]] = cnt;
            cnt++;
        }
    }

    if(K == 0)
    {
        cout << neq(a,b) << "\n";
        return;
    }

    if(K > cnt)
    {
        cout << neq(b,b) << "\n";
        return;
    }

    int resp = 0;
    for(int i = 0; i < (1LL << cnt); i++)
    {
        if(__builtin_popcount(i) > K) continue;
        string temp;

        for(int j = 0; j < a.size(); j++)
        {
            if((1LL << rev[a[j]]) & i) temp += b[j];
            else temp += a[j];
        }

        // cerr << temp << "||\n";
        resp = max(resp,neq(temp,b));
    }
    // cerr << neq(b,b) << "||\n";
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
