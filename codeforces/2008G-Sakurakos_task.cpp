#include <iostream>

using namespace std;

#define int long long

int gcd(int a, int b){
    if (b == 0) return a;

    return gcd(b, a%b);
}

void solve(){
    int N, K; cin >> N >> K;

    int g; cin >> g;
    for (int i=1; i<N; ++i){
        int x; cin >> x;

        g = gcd(g, x);
    }

    if (N == 1){
        int x = K-1;
        cout << x + (g <= x) << '\n';
        return;
    }

    if (N*(g-1) <= K){
        cout << N+K-1 << '\n';
        return;
    }

    int M = (K+g-2) / (g-1);
    cout << (M-1)*g+1 + ((K-1) % (g-1)) << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}