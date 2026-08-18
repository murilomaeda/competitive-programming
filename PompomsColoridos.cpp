#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAXN = 1e5 + 10;
int v[MAXN],psum[MAXN];

int seg[MAXN*4];

void build(int pos, int ini, int fim)
{
    if(ini == fim)
    {
        seg[pos] = v[ini];
        return;
    }

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    build(e,ini,m);
    build(d,m+1,fim);

    seg[pos] = max(seg[e],seg[d]);
}

int query(int pos, int ini, int fim,int p, int q)
{
    if(p > fim || q < ini) return 0;

    if(p <= ini && fim <= q)
        return seg[pos];

    int m = (ini + fim)/2;
    int e = pos*2, d = pos*2 + 1;

    return max(query(e,ini,m,p,q),query(d,m+1,fim,p,q));
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;

    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
        psum[i] = psum[i - 1] + v[i];
    }

    build(1,1,N);

    int Q; cin >> Q;

    while(Q--)
    {
        int a,b; cin >> a >> b;

        int sum = psum[b] - psum[a - 1];
        int mx = query(1,1,N,a,b);

        // cerr << sum << "||\n";

        if(mx > sum - mx)
        {
            cout << sum - mx << "\n";
        }
        else
        {
            if(sum % 2 == 0)
                cout << sum/2 << "\n";
            else
                cout << (sum - 1)/2 << "\n";
        }
    }
}
