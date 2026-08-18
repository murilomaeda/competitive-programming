#include<bits/stdc++.h>
#define int long long
using namespace std;
 
void solve(int cnt)
{
    int N,A,B; cin >> N >> A >> B;

    cout << "Case #" << cnt << ": ";
    for(int i = 1; i <= 2*N - 1; i++)
        cout << 1 << " ";
    cout << B << "\n";

}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;
    int cnt = 1;
    while(cnt <= T)
        solve(cnt++);
}
