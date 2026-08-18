#include<bits/stdc++.h>
using namespace std;

map<string,int> marc;
vector<string> v;
int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    for(int i = 0; i < n; i++)
    {
        string s; cin >> s;
        v.push_back(s);
        map<string, bool> ja;
        for(int j = 0; j < s.size(); j++)
        {
            for(int k = 1; j + k - 1 < s.size(); k++)
            {
                // cerr << s.substr(j,k) << "||\n";
                string cur = s.substr(j,k);
                if(ja[cur]) continue;
                else ja[cur] = true;
                marc[s.substr(j,k)]++;
            }
        }
    }

    int cnt = 0;
    for(int i = 0; i < n; i++)
    {
        string s = v[i];
        marc[s]--;

        // cerr << marc[s] << " " << s << "||\n";
        cnt += marc[s];

        marc[s]++;
    }

    cout << cnt;
}
