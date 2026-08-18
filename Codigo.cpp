#include<bits/stdc++.h>
using namespace std;

map<string,bool> pref;
map<string,bool> suf;

int main()
{
    cin.tie(0) -> sync_with_stdio(0);
    int n; cin >> n;

    for(int i = 0; i < n; i++)
    {
        string cur; cin >> cur;
        for(int j = 1; j <= 10; j++)
        {
            string pAt = cur.substr(0,j);
            string sAt = cur.substr(j,10-j);



            if((suf[pAt] && pref[sAt]) || suf[cur] || pref[cur])
            {
                cout << cur;
                return 0;
            }
        }

        for(int j = 1; j <= 10; j++)
        {
            string pAt = cur.substr(0,j);
            string sAt = cur.substr(j,10-j);

            pref[pAt] = true;
            suf[sAt] = true;
        }
    }

    cout << "ok";
}
