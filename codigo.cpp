#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    string s; cin >> s;

    //vamos considerar que já estamos incluindo o primeiro caractere
    int k = 1;
    for(int i = 1; i < s.length(); i++)
    {
        if(s[i] == s[i-1]) k++;

        if(s[i] != s[i-1])
        {
            cout << k << " " << s[i-1] << " ";
            k = 1;
        }
    }

    cout << k << " " << s[s.length() - 1];

}
