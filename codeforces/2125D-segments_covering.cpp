#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MOD = 998244353;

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

int neg(int p){
    return  (1 - p + MOD) % MOD;
}

void solve(){
    int N, M; cin >> N >> M;

    vector<vector<int> > segs(M+1);
    vector<vector<int> > prob(M+1);
    for (int i=0; i<N; ++i){
        int l, r, p, q; cin >> l >> r >> p >> q;
        
        segs[l].push_back(r);
        prob[l].push_back(p * inv(q) % MOD);
    }

    vector<int> dp(M+2, 0); dp[M+1] = 1;
    vector<int> dpMult(M+2, 1); dpMult[M+1] = 1;
    for (int i=M; i>=1; --i){
        dpMult[i] = dpMult[i+1];
        for (int p : prob[i]){
            dpMult[i] = dpMult[i] * neg(p) % MOD;
        }

        for (int j=0; j<(int)segs[i].size(); ++j){
            int r = segs[i][j];
            int p = prob[i][j];

            dp[i] += dpMult[i] * inv(dpMult[r+1]) % MOD * inv(neg(p)) % MOD * p % MOD * dp[r+1] % MOD;
            dp[i] %= MOD;
        }
    }

    cout << dp[1] % MOD << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}