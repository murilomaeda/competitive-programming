#include<bits/stdc++.h>
using namespace std;

#define int long long
#define pii pair<int, int>
#define pb push_back
const int MAXN = 510;

int n, m, t;
int M[MAXN][MAXN];
int freq[MAXN][MAXN];
int dx[] = {0, 0, 0, -1, 1};
int dy[] = {0, -1, 1, 0, 0};

int32_t main(){
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    cin >> n >> m >> t;
    for(int i=1; i<=n; ++i){
        for(int j=1; j<=m; ++j){
            cin >> M[i][j];
        }
    }

    vector<pii> G(t+10), A(t+10);
    for(int i=1; i<=t; ++i){
        int u, v; cin >> u >> v;
        G[i] = {u, v};
    }

    for(int i=1; i<=t; ++i){
        int u, v; cin >> u >> v;
        A[i] = {u, v};
    }

    int resp_a = 0, resp_g = 0;
    for(int i=1; i<=t; ++i){
        auto [gx, gy] = G[i];
        auto [ax, ay] = A[i];

        vector<pii> pos;
        for(int k=0; k<5; ++k){
            int viz_gx = gx + dx[k], viz_gy = gy + dy[k];
            if(viz_gx<1 || viz_gx>n || viz_gy<1 || viz_gy>m) continue;
            freq[viz_gx][viz_gy]+=1;
            pos.pb({viz_gx, viz_gy});
        }

        for(int k=0; k<5; ++k){
            int viz_ax = ax + dx[k], viz_ay = ay + dy[k];
            if(viz_ax<1 || viz_ax>n || viz_ay<1 || viz_ay>m) continue;
            freq[viz_ax][viz_ay]+=2;
            pos.pb({viz_ax, viz_ay});
        }

        for(auto [x, y]:pos){
            if(freq[x][y]==1){
                resp_g += M[x][y];
                M[x][y] = 0;
            }else if(freq[x][y]==2){
                resp_a += M[x][y];
                M[x][y] = 0;
            }
            freq[x][y] = 0;
        }
    }

    cout << resp_g << " " << resp_a << "\n";

}