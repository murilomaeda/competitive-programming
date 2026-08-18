#include<bits/stdc++.h>
#define int long long
using namespace std;

void solve()
{
    int A,B,R; cin >> A >> B >> R;

    if(A < B) swap(A,B);

    int maior = 0;
    for(int i = 0; i <= 60; i++)
    {
        int cur = 1LL << i;
        if((cur & A) && !(cur & B)) maior = i;
    }

    int X = 0;
    for(int i = maior - 1; i >= 0; i--)
    {
        int cur = 1LL << i;
        if((A & cur) && !(B & cur))
        {
            if((X|cur) <= R)
                X = (X|cur);
        }
    }

    cout << ((A^X) - (B^X)) << "\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);

    int T; cin >> T;

    while(T--)
        solve();
}
