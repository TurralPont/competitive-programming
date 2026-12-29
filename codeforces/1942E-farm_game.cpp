#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define int long long

const int MOD = 998244353;
const int MAX_N = 1e6+67;

int fact[MAX_N], invFact[MAX_N];

int pot(int a, int b){
    if (b == 0) return 1;

    int x = pot(a, b/2);
    if (b & 1){
        return x*x %MOD *a %MOD;
    } else {
        return x*x %MOD;
    }
} 

void init(){
    fact[0] = invFact[0] = 1;
    for (int i=1; i<MAX_N; ++i){
        fact[i] = i*fact[i-1]%MOD;
        invFact[i] = pot(fact[i], MOD-2);
    }
}

int C(int n, int m){
    return fact[n] * invFact[m] %MOD * invFact[n-m] %MOD;
}

int CR(int n, int m){
    return C(n+m-1, m);
}

// S = 2(C(L, 2N) - sum (d even) CR(N, d/2)*CR(N+1,L-2N-d))
void solve(){
    int L, N; cin >> L >> N;

    int res = C(L, 2*N);
    int free = L-2*N;
    for (int d=0; d<=free; d+=2){
        int sub = CR(N, d/2)*CR(N+1, free-d)%MOD;
        res = (res-sub+MOD)%MOD;
    }
    res = 2*res %MOD;

    cout << res % MOD << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    init();

    int T; cin >> T;
    while (T--) solve();
    return 0;
}