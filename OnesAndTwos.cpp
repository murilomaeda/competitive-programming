#include<bits/stdc++.h>
#define int long long
using namespace std;
 
void solve()
{
    int N,Q; cin >> N >> Q;

    vector<int> v(N + 1);
    set<int> ones;
    int tot = 0;
    for(int i = 1; i <= N; i++)
    {
        cin >> v[i];
        tot += v[i];
        if(v[i] == 1) ones.insert(i);
    }


    while(Q--)
    {
        int type; cin >> type;

        if(type == 1)
        {
            int s; cin >> s;

            if(s > tot) cout << "NO\n";
            else
            {
                if(s%2 == tot%2) cout << "YES\n";
                else if(ones.empty()) cout << "NO\n";
                else 
                {
                    int op1 = *ones.begin();
                    int op2 = *(--ones.end());

                    int greatest = max(tot - 1 - 2*(op1 - 1),tot - 1 - 2*(N - op2));

                    if(s <= greatest) cout << "YES\n";
                    else cout << "NO\n";
                }
            }
        }
        else
        {
            int id,num; cin >> id >> num;
            if(v[id] != num)
            {
                if(num == 1)
                {
                    ones.insert(id);
                    tot--;
                }
                else
                {
                    ones.erase(id);
                    tot++;
                }
            }
            v[id] = num;
        }
    }
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
