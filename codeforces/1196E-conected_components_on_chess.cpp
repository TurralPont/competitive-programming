#include <iostream>
#include <string>

using namespace std;

void solve(){
    int B, W; cin >> B >> W;

    bool swapped= (B < W);
    if (B < W) swap(B, W);

    if (B > W*3 + 1){
        cout << "NO\n";
        return;
    }

    cout << "YES\n";

    // linea (2,1) --> (2,x)
    int ix=2 + swapped; // we start at black,  or white

    cout << "2 " << 1 + swapped << '\n'; 
    --B;

    while (W > 0){
        cout << "2 " << ix << '\n';
        if (B > 0) cout << "2 " << ix + 1 << '\n';
        --B; --W;
        ix+=2;
    }

    ix = 2 + swapped;
    while (B > 0){
        cout << "1 " << ix << '\n';
        if (B > 1) cout << "3 " << ix << '\n';
        B-=2;
        ix+=2;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}