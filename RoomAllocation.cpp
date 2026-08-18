#include <bits/stdc++.h>
#define ll long long
using namespace std;

bool ord(array<ll, 3>a, array<ll, 3>b){

    if(a[1] != b[1]) return a[1] < b[1];
    return a[0] > b[0];

}

int main(){
    
    int n;
    cin >> n;

    vector<array <ll,3>> v(n+1);

    for(int i=1; i<=n; i++){
        cin >> v[i][0] >> v[i][1];

        v[i][2] = i;
    }

    set<pair<ll,ll>> st;
    vector<ll> cara(n+1);

    sort(v.begin() + 1, v.end(), ord);

    ll cnt = 1;

    st.insert({v[1][1], 1});
    cara[v[1][2]] = 1;

    for(int i=2; i<=n; i++){

        if(v[i][0] <= st.begin() -> first){
            cnt++;
            st.insert({v[i][1], cnt});

            cara[v[i][2]] = cnt;
        }
        else{
            auto it = --st.lower_bound({v[i][0], 0});

            ll id = (it) -> second;     
            
            cara[v[i][2]] = id;

            st.erase(it);
            st.insert({v[i][1], id});

        }
    }

    cout << cnt << '\n';
    for(int i=1; i<=n; i++){
        cout << cara[i] << ' ';
    }

    return 0;
}