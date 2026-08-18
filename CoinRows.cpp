#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;

void solve()
{
    int n; cin >> n;

    vector<int> v1(n+5);
    vector<int> v2(n+5);

    vector<int> pv1(n+5);
    vector<int> pv2(n+5);

    for(int i = 1; i <= n; i++)
    {
        cin >> v1[i];
    }

    for(int i = n; i >= 1; i--)
    {
        pv1[i] = pv1[i+1] + v1[i];
    }

    for(int i = 1; i <= n; i++)
    {
        cin >> v2[i];
        pv2[i] = pv2[i-1] + v2[i];
    }

    int resp = INF;
    for(int i = 1; i <= n; i++)
    {
        // cerr << pv1[i + 1] << " " << pv2[i-1] << "||\n";

        if(pv1[i + 1] < resp && pv2[i - 1] < resp) resp = max(pv1[i + 1], pv2[i-1]);
    }

    cout << resp << "\n";
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int t; cin >> t;

    while(t--) solve();


}
