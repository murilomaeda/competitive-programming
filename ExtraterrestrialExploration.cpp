#include<bits/stdc++.h>
#define int long long
using namespace std;

int query(int i)
{
    cout << "? " << i << endl;
    int x; cin >> x;
    return x;
}

int32_t main()
{
    // cin.tie(0)->sync_with_stdio(0);
    int N; cin >> N;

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
        cout << "! " << 1 << " " << opt1 << " " << N << endl;
    else if(opt2 != 1 and opt2 != N)
        cout << "! " << 1 << " " << opt2 << " " << N << endl;
    else
        cout << "! " << 1 << " " << 2 << " " << N << endl;

}
