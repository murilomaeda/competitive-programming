#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f
using namespace std;
const int MAXN = 3e5 + 10;

int v[MAXN];

int ord(int l, int r)
{
    if(l == r) return 0;
    int resp = 0;
    int m = (l + r)/2;

    int mnL = INF, mxL = 0;

    for(int i = l; i <= m; i++)
    {
        mnL = min(mnL,v[i]);
        mxL = max(mxL,v[i]);
    }

    int mnR = INF, mxR = 0;

    for(int i = m+1; i <= r; i++)
    {
        mnR = min(mnR,v[i]);
        mxR = max(mxR,v[i]);
    }

    if(mnL > mxR) resp++;
    else if(mxL < mnR) {}
    else return -1;
    
    int L = ord(l,m);
    int R = ord(m+1,r);

    if(L == -1 or R == -1) return -1;
    else return (resp + L + R);
}
 
void solve()
{
    int m; cin >> m;
    for(int i = 1; i <= m; i++) cin >> v[i];

    int resp = ord(1,m);
    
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
