#include <bits/stdc++.h>
#define ll long long
using namespace std;

int main(){
    
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> v(n+1), pai(n+1);

    set<int> cnt;

    for(int i=1; i<=n; i++){
        int x, valor;
        cin >> x >> valor;

        if(i == 1){
            v[i] = valor;
            pai[i] = 1;
            continue;
        }

        v[i] = valor;
        pai[i] = x;

        if(v[x] < v[i]) cnt.insert(pai[i]);
    }

    int t;
    cin >> t;

    cout << (int)cnt.size() << '\n';

    while(t--){
        int k, valor;
        cin >> k >> valor;

        v[k] = valor;
        cnt.clear();

        for(int i=1; i<=n; i++){
            if(v[pai[i]] < v[i]) cnt.insert(pai[i]);
        }
        
        cout << (int)cnt.size() << '\n';
    }

    return 0;
}