#include <iostream>

using namespace std;

#define int long long

const int MOD = 1e9 + 7;
const int MAX = 1e6+1;

int fact[MAX];

int pot(int a, int b){
    if (b == 0) return 1;

    int x = pot(a, b/2);
    if (b % 2 == 0) {
        return x*x % MOD;
    } else {
        return x*x % MOD *a % MOD;
    }

}

int inv(int n){
    return pot(n, MOD-2);
}

void solve(){
    int n, m; cin >> n >> m;

    cout << fact[n] * inv(fact[m]) % MOD * inv(fact[n-m]) % MOD << '\n';
}

void init(){
    fact[0] = 1;
    for (int i=1; i<=MAX; ++i){
        fact[i] = fact[i-1] * i % MOD;
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    init();

    int T; cin >> T;
    while (T--) solve();
    return 0;
}