// Source: https://usaco.guide/general/io

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin>>t;
    int ct[t+1];
    int mark[26];

    for ( int i =1; i<=t; i++) {
        cin>>ct[i];
        string s;
        cin>>s;
        for(int j = 0; j < 26; j++)
            mark[j] = 2;
        for ( int j =0; j<ct[i]; j++) {
            if( mark[s[j] - 'a'] == 2){
                if ( i%2==0 ) {
                    mark[s[j] - 'a'] = 1;
                    s[j] = '1';
                }
                else{
                    mark[s[j] - 'a'] = 0;
                    s[j] = '0';
                }
            }
            else{
                s[j] = mark[s[j] - 'a'] + '0';
            }
        }
        cout<<s<<endl;
    }
}
