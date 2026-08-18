#include<bits/stdc++.h>
#define int long long
using namespace std;
 
void solve()
{
    int S,Q; cin >> S >> Q;

    vector<int> div;

    for(int i = 1; i <= sqrt(S) + 1; i++)
    {
        if(i*i > S) continue;
        if(S%i == 0)
        {
            div.push_back(i);
            div.push_back(S/i);
        }
    }

    sort(div.begin(),div.end());
    vector<int> alt(div.size());
    vector<int> psum(div.size());

    for(int i = 0; i < alt.size(); i++)
    {
        alt[i] = S/div[i];
        int ant = 0,dif = 0;
        if(i != 0) {ant = psum[i - 1]; dif = div[i - 1];}
        psum[i] = ant + (div[i] - dif)*(alt[i]);
    }

    reverse(alt.begin(),alt.end());

    while(Q--)
    {
        int x,y; cin >> x >> y;

        int id = lower_bound(div.begin(),div.end(),x) - div.begin();
        int rev = lower_bound(alt.begin(),alt.end(),y) - alt.begin(); rev = (alt.size() - 1) - rev;

        //De rev pra tras eh tudo y

        if(rev >= id)
        {
            cout << x*y << "\n";
        }
        else
        {   
            int rid = alt.size() - 1 - id;
            if(id == 0)
            {
                cout << min(y,alt[rid]) << "\n";
            }
            else
                cout << div[rev]*y + alt[rid]*(x - div[id - 1]) + psum[id - 1] - psum[rev] << "\n";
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
