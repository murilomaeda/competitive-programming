#include<bits/stdc++.h>
using namespace std;

void solve()
{
    int n; cin >> n;

    // int ant = 1;
    int resp = 0;
    int ln = 0;
    for(int i = 0; i < n; i++)
    {
        int cur; cin >> cur;
        if(cur == 0) ln++;
        else ln = 0;
        resp = max(resp,ln);
    }
    cout << resp << "\n";
}
int main()
{
    int t; cin >> t;
    while(t--) solve();
}
