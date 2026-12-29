#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
    int x, y; cin >> x >> y;

    if (x > y || (x==0 && y%2==0)) {
        cout << "NO\n";
        return;
    }
    cout << "YES\n";

    if (x == 0){
        for (int i=2; i<=y; ++i){
            cout << "1 " << i << '\n';
        }
        return;
    }

    for (int i=1; i<2*x; ++i){
        cout << i << ' ' << i+1 << '\n';
    }

    y -= x;
    int u = (y%2==0 ? 1 : 2);
    for (int i=0; i<y; ++i){
        cout << u << ' ' << 2*x+1+i << '\n';
    }
} 

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}   