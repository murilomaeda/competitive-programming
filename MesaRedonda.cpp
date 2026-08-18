#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int a,b; cin >> a >> b;
    a = a%3;
    b = b%3;
    if(a == b) b = (b+1)%3;
    for(int i = 0; i < 3; i++) if(i != a && i != b) cout << i; 
}
