# include <bits/stdc++.h>
using namespace std;

int main () {
    int p; cin>>p;
    int a1 [101];
    int x = 0,  y = 0;

    for ( int i = 1; i<= p; i++ ) {
        cin>>a1[i];
    }

    int c; cin>>c;
    int a2 [101];

    for ( int i = 1; i<= c; i++ ) {
        cin>>a2[i];
    }

    cout << 0 << " " << 0 << "\n";
    for ( int i = 1;i <= 100; i++ ) {
        int a = 0; 
        for ( int j = 1;j <= p; j++ ) {
            if ( i == a1[j] ) {
                x++;
                a++;
            }
            else {
                continue;
            }
        }
        for ( int j = 1; j <= c; j++ ) {
            if ( i == a2[j] ) {
                y++;
                a++;
            }
            else {
                continue;
            }
        }
        if(a > 0)
        	cout << x << " " << y << "\n";
    }
}
