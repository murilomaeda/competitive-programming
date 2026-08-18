#include<bits/stdc++.h>
#define int long long
using namespace std;
 
vector<int> v;
int cnt;
int query(int i)
{
    cnt++;
    if(cnt > 50)
    {
        cout << "BOOM";
        return -1;
    }
    return v[i];
}

int32_t main()
{
    // cin.tie(0)->sync_with_stdio(0);
    int N; cin >> N;
    v = vector<int>(N + 1);
    for(int i = 1; i <= N; i++) cin >> v[i];

    int a = query(1), b = query(N);

    int mid = (b - a)/2;

    int l = 1, r = N;

    int resp1 = 0;
    while(l < r)
    {
        int m = (l + r + 1)/2;
        int val = query(m);
        if(val - a <= mid) {resp1 = val - a; l = m;}
        else r = m - 1;
    }
    int opt1 = l;

    l = 1, r = N;

    int resp2 = 0;
    while(l < r)
    {
        int m = (l + r)/2;
        int val = query(m);
        if(b - val <= mid) {resp2 = b - val; r = m;}
        else l = m + 1;
    }

    int opt2 = r;
    if(opt1 != N and opt1 != 1 and abs(resp1 - mid) <= abs(resp2 - mid))
    {
        double resp = sqrt(v[N] - v[1]) + sqrt(v[N] - v[opt1]) + sqrt(v[opt1] - v[1]);
        cout << resp << "\n";
        // cerr << 1 << " " << opt1 << " " << N << endl;
    }
    else if(opt2 != 1 and opt2 != N)
    {
        double resp = sqrt(v[N] - v[1]) + sqrt(v[N] - v[opt2]) + sqrt(v[opt2] - v[1]);
        cout << resp << "\n";
        // cerr << 1 << " " << opt2 << " " << N << endl;
    }
    

}
