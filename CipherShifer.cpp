#include<bits/stdc++.h>
using namespace std;

void solve()
{
    int n; cin >> n;

    string s = "";
    char cur;
    int cnt = 1;
    while(cnt < n)
    {
        cin >> cur; cnt++;
        char bonga; cin >> bonga; cnt++;
        while(bonga != cur) {cin >> bonga; cnt++;}

        // cerr << cnt << "\n";
        s += cur;
    }

    cout << s << "\n";
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--) solve();
}
