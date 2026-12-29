#include <iostream>

using namespace std;

#define int long long

void solve(){
    int M, H; cin >> M >> H;

    int besos = H*M + M*(M-1)/2;
    int manos = H*(H-1)/2;

    cout << besos  << ' ' << manos << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}