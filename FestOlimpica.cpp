#include<bits/stdc++.h>
using namespace std;
const int MAXM = 5e3 + 10;
const int MAXN = 5e5 + 10;
int main()
{
    int n,m; cin >> n >> m;

    int exp = pow(2,m);

    int lim = log(n)/log(2);

    if(m > lim) cout << 1;
    else
    {
        int cnt = 0;
        for(int i = 0; (i*exp) + 1 <= n && cnt <= 10000; i++)
        {
            cout << (i*exp) + 1 << "\n";
            cnt++;
        }
    }
}
