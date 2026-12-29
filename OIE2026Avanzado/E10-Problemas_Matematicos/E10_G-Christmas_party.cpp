#include <iostream>

using namespace std;

#define int long long

const int MOD = 1e9+7;
const int MAX = 1e6+1;

int fact[MAX];

int pot(int a, int b){
    if (b == 0) return 1;

    int x = pot(a, b/2);
    if ( b % 2 == 0){
        return x*x % MOD;
    } else {
        return x*x % MOD *a % MOD;
    }
}

int inv(int n){
    return pot(n, MOD-2);
}

int D1(int n){
    int res = 0;
    for (int k=0; k<=n; ++k){
        if (k % 2 == 0){
            res = (res+inv(fact[k])) % MOD;
        } else {
            res = (res-inv(fact[k])) % MOD;
        }
    }

    res = (res + MOD) % MOD;
    res = res * fact[n] % MOD;

    return res;
}

int D2(int n){
    if (n == 0) return 1;
    if (n == 1) return 0;
    if (n == 2) return 1; 

    int a = 0,b = 1, c;
    for (int k = 3; k <= n; ++k){
        c = (k - 1) * ((a + b) % MOD) % MOD;
        a = b;
        b = c;
    }
    return b;
}

void solve(){
    int n; cin >> n;

    cout << D1(n) << '\n';
}


signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    fact[0] = 1;
    for (int i=1; i<=MAX; ++i){
        fact[i] = i * fact[i-1] % MOD;
    }

    solve();
    return 0;
}