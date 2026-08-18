    #include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e6 + 10;
int v[MAXN];
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,d; cin  >> n >> d;
    for(int i = 0; i < n; i++) cin >> v[i];

    int l = 0, r = 0;
    int scur = v[0];
    int resp = 0;
    while(r < n && l <= r)
    {
        if(scur <= d)
        {
            resp = max(resp,r-l + 1);
            r++;
            scur += v[r];
        }
        else
        {
            scur -= v[l];
            l++;
        }
    }
    cout << resp;
}
