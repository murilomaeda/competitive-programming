#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int candies; cin >> candies;

    vector<int> s;
    for(int i = 0; i < 3; i++)
    {
        int a; cin >> a;
        s.push_back(a);
    }

    sort(s.begin(),s.end());

    int cur = 0;
    int resp = -1;
    for(int i = 0; i < s.size(); i++)
    {
        cur += s[i];
        if(cur > candies) {resp = i; break;}
    }
    if(resp == -1) resp = 3;
    cout << resp;
}
