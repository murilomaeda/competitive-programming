#include<bits/stdc++.h>
using namespace std;

void solve()
{
    int n; cin >> n;
    multiset<int> aux;
    for(int i = 0; i < n; i++)
    {
        int a; cin >> a;
        aux.insert(a);
    }

    int resp = 0;
    while(aux.size() > 1)
    {
        resp += *(--aux.end());
        resp -= *(aux.begin());
        // cerr << *(--aux.end()) << " " << *(aux.begin()) << "||\n";

        aux.erase(--aux.end());
        aux.erase(aux.begin());
    }
    cout << resp << "\n";
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--) solve();
}
