#include<bits/stdc++.h>
#define int long long
using namespace std;
int resp;
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n,m; cin >> n >> m;

    for(int i = 1; i <= m; i++)
    {
        int sobrou = n - i;

        if(2*m < sobrou) continue;

        int menor = max(1LL,sobrou - m);

        int maior = min(sobrou - 1LL,m);

        resp += (maior - menor + 1);
    }


    cout << resp;
}
