#include<bits/stdc++.h>
using namespace std;

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    int a,b; cin >> a >> b;
    int x,y; cin >> x >> y;

    if(a*x > b*y) cout << "1\n";
    else if(a*x < b*y) cout << "2\n";
    else cout << "0\n";
}
