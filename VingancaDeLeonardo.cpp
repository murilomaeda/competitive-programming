#include<bits/stdc++.h>
using namespace std;
int main()
{
    cin.tie(0)->sync_with_stdio(0);

    string s; cin >> s;

    string t1 = "0";
    string t2 = "1";

    int passos = 1;
    while(t1.size() < s.size())
    {
        string a1, a2;
        passos++;
        for(int i = 0; i < t1.size(); i++)
        {
            if(t1[i] == '0') a1 += "01";
            else a1 += "10";

            if(t2[i] == '0') a2 += "01";
            else a2 += "10";

            // cerr << a1 << "\n" << a2 << "||\n";
        }

        t1 = a1;
        t2 = a2;
    }

    // cerr << passos << "||\n";
    // cerr << t1 << "\n" << t2 << "||\n";
    if(t1 == s || t2 == s) cout << passos;
    else cout << s.size();
}
