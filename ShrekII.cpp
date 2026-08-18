#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int a,b; cin >> a >> b;
    if(a%2 == 0 && b%2 == 0) cout << "N";
    else
    {
        if(a%2 == 1 && b%2 == 1) cout << "S\nA B";
        else if(a%2 == 1) cout << "S\nA";
        else cout << "S\nB";
    }
}
