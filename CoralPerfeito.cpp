#include<bits/stdc++.h>
using namespace std;

void solve(int n)
{
    int sum = 0;
    vector<int> v(n+1);

    for(int i = 0; i < n; i++) {cin >> v[i]; sum += v[i];}

    if(sum % n != 0) {cout << "-1\n"; return;}
    sum /= n;

    int resp = 2;
    for(int i = 0; i < n; i++) {resp += abs(sum - v[i]);}

    cout << resp/2 << "\n";
}
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n;
    while(cin >> n) solve(n);
}
