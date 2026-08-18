#include<bits/stdc++.h>
using namespace std;

void solve(int N)
{
    if(N == -1) return;

    vector<int> v(N + 1);

    bool dah = true;
    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
        if(v[i] > i) dah = false;
    }


    int cur = 0;
    for(int i = N; i >= 1; i--)
    {
        if((cur + v[i])%i != 0) dah = false;
        cur += (cur + v[i])/i;
    }

    if(dah)
        cout << "S\n";
    else
        cout << "N\n";


}
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int N;
    while(cin >> N)
        solve(N);
}
