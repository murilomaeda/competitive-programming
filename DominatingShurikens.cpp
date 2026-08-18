#include<bits/stdc++.h>
using namespace std;
#define ll long long

const int MOD = 1e9+7;

int add(ll a, ll b){
    a %= MOD;
    b %= MOD;
    if((a+b)%MOD==0) return MOD;    
    return (a+b)%MOD;
}

vector<int> seg, e, d, lz;
int id = 0;
int create(){
    seg.push_back(0);
    e.push_back(0);
    d.push_back(0);
    lz.push_back(0);
    return seg.size() - 1;
}

void refresh(int pos, long long ini, long long fim){
    if(lz[pos]==0) return;

    seg[pos] = add(seg[pos], lz[pos]*((fim-ini+1)%MOD));
    if(ini<fim){
        if(!e[pos]){ int aux = create(); e[pos] = aux; }
        if(!d[pos]){ int aux = create(); d[pos] = aux; }
        lz[e[pos]] = add(lz[e[pos]], lz[pos]);
        lz[d[pos]] = add(lz[d[pos]], lz[pos]);
    }

    lz[pos] = 0;
}

void update(int pos, long long ini, long long fim, long long l, long long r, int val){
    refresh(pos, ini, fim);
    if(r<ini || fim<l) return;
    if(l<=ini && fim<=r){
        lz[pos] = add(lz[pos], val);
        refresh(pos, ini, fim);
        return;
    }

    long long m = (ini+fim)/2;
    if(!e[pos]){ int aux = create(); e[pos] = aux; }
    if(!d[pos]){ int aux = create(); d[pos] = aux; }
    update(e[pos], ini, m, l, r, val);
    update(d[pos], m+1, fim, l, r, val);
    seg[pos] = add(seg[e[pos]], seg[d[pos]]);
}

int query(int pos, long long ini, long long fim, long long l, long long r){
    refresh(pos, ini, fim);
    if(r<ini || fim<l) return 0;
    if(l<=ini && fim<=r) return seg[pos]%MOD;

    long long m = (ini+fim)/2;
    return add(query(e[pos], ini, m, l, r), query(d[pos], m+1, fim, l, r));
}

int32_t main(){
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    create(); create();
    long long n, q; cin >> n >> q;
    while(q--){
        int op; cin >> op;
        if(op==1){
            long long l, r; cin >> l >> r;
            cout << query(1, 1, n, l, r)%MOD << "\n";
        }else{
            long long L, R, k, x; cin >> L >> R >> k >> x;
            long long new_l, new_r;

            if(n/L < k) continue;
            if(n/R > k) continue;

            if(n/L==k) new_l = L;
            else{
                long long l = L, r = R;
                while(l+1<r){
                    long long m = (l+r)/2;
                    if(n/m > k) l = m;
                    else r = m;
                }
                new_l = r;
            }
            if(n/new_l!=k) continue;

            if(n/R==k) new_r = R;
            else{
                long long l = L, r = R;
                while(l+1<r){
                    long long m = (l+r)/2;
                    if(n/m < k) r = m;
                    else l = m;
                }
                new_r = l;
            }
            if(n/new_r!=k) continue;
            
            update(1, 1, n, new_l, new_r, x);
        }
    }
}