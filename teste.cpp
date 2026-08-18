// #pragma GCC optimize("O3")
// #pragma GCC optimize("unroll-loops")
#include<bits/stdc++.h>
using namespace std;

#define int long long
#define pb push_back
const int INF = 1e18+10;

// vector<int> get_divs(int n){
//     vector<int> divs;
//     for(int i=1; i*i<=n; ++i){
//         if(n%i) continue;
//         if(i*i==n) divs.pb(i);
//         else{
//             divs.pb(i);
//             divs.pb(n/i);
//         }
//     }
//     //sort(divs.begin(), divs.end());
//     return divs;
// }

/*int pot(int b, int e){
    //cerr << b << " " << e << "\n";
    if(e==0) return 1;
    if(e==1) return b;
    int aux = pot(b, e/2);
    if(aux>=INF) return INF;
    if(aux>=1e6) return INF;
    if(e%2){
        if(b*aux>=1e9) return INF;
        return b*aux*aux;
    }
    else return aux*aux;
}*/

int pot(int b, int e){
    int ret = 1;
    while(e>0){
        --e;
        ret*=b;
        if(ret>=INF) return INF;
    }
    return ret;
}

vector<int> convert(int n, int b){
    // cerr << log(n) << " " << log(b) << " " << n << " " << b << "||\n";
    int pos = log(n)/log(b) + 1;
    vector<int> v(pos + 1);
    int p = pot(b, pos);
    for(int i=pos; i>=0; --i){
        if(p > n) p = pot(b,i);
        int k = n/p;
        v[i] = k;
        n -= p*k;
        p /= b;
    }
    return v;
}

bool is_pal(vector<int> &v){
    int n = v.size();
    int id = n-1;
    while(id>=0 && v[id]==0) --id;
    int i = id, j = 0;
    while(i>j){
        if(v[i]!=v[j]) return false;
        --i, ++j;
    }
    return true;
}

int32_t main(){
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    int n; cin >> n;
    // vector<int> divs = get_divs(n);
    vector<int> resp;
    // for(int div:divs){
    //     int b = n/div - 1;
    //     if(b<2 || b>n || b*b<=n || div>=b) continue;
    //     resp.pb(b);

    //     /*if(b<2 || b>n || b*b<=n || div>=b) continue;
    //     vector<int> v = convert(n, b);
    //     if(is_pal(v)){
    //         resp.pb(b);
    //     }*/
    // }

    for(int i=1; i*i<=n; ++i)
    {
        if(i > 1)
        {
            vector<int> v = convert(n, i);
            if(is_pal(v))
                resp.pb(i);
        }

        if(n%i) continue;
        int div = i;
        int b = n/div - 1;

        if(!(b<2 || b>n || b*b<=n || div>=b)) resp.pb(b);
        if(div >= b) break;
    }   

    sort(resp.begin(), resp.end());
    resp.erase(unique(resp.begin(), resp.end()), resp.end());

    if(resp.size()==0) cout << "*\n";
    else{
        for(int val:resp) cout << val << " ";
        cout << "\n";
    }
    
}