#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    int subs = 0, cons = 0;
    for(int i = 0; i < n; i++)
    {
        int cur; cin >> cur;

        if(cur < 50) subs++;
        else if(cur < 85) cons++;
    }

    cout << subs << " " << cons;
}
