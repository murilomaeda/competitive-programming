#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 1e2 + 10;
vector<int> v;
int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int k; cin >> k;
    for(int i = 0; i < k; i++)
    {
        int a; cin >> a;

        if(v.size() >= 2)
        {
            for(int j = 0; j < v.size(); j++)
            {
                for(int k = j + 1; k < v.size(); k++)
                {
                    vector<int> aux;
                    aux.push_back(a);
                    aux.push_back(v[j]);
                    aux.push_back(v[k]);
                    sort(aux.begin(),aux.end());
                    if(aux[0] + aux[1] > aux[2])
                    {
                        cout << i + 1;
                        return 0;
                    }
                    // cerr << aux[0] << " " << aux[1] << " " << aux[2];
                }
            }
        }
        v.push_back(a);
    }
    cout << "-1";

}
