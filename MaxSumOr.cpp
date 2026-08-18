#include<bits/stdc++.h>
#define int long long
using namespace std;
 
void solve()
{
    int l,r; cin >> l >> r;

   	vector<int> resp(r - l + 1),rev(r - l + 1);
   	int pot = 1;
   	while(pot <= 2*r) pot *= 2;

   	for(int i = 0; i < resp.size(); i++) resp[i] = -1;

    for(int i = 31; i >= 0; i--)
    {
        int exp = (1LL << i);

        vector<int> lef,rig; 
        for(int j = l; j <= r; j++)
        {
            if(resp[j - l] != -1) continue;
            if(j&(exp)) rig.push_back(j);
            else lef.push_back(j);
        }

        for(int x : rig)
        {
            if(lef.size() == 0) break;
            resp[x - l] = lef.back();
            resp[lef.back() - l] = x;
            lef.pop_back();
        }
    }

   	int aux = 0;
   	for(int i = 0; i < resp.size(); i++) {if(resp[i] == -1) {resp[i] = i + l;} aux += ((i+l)|resp[i]);}

   	cout << aux << "\n";
   	for(int x : resp) cout << x << " ";
   	cout << "\n";
}

int32_t main()
{
    cin.tie(0)->sync_with_stdio(0);
    int T = 1;
    cin >> T;

    while(T--)
        solve();
}
