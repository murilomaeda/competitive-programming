#include<bits/stdc++.h>
#define int long long
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;

    int resp = 0;
    for(int i = 1; i <= n; i++)
        resp += abs(i - (n - i + 1));
    cout << resp;
}
