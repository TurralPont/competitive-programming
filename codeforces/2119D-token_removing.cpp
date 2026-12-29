#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
    int N, MOD; cin >> N >> MOD;

    vector<vector<int> > dp(N+1, vector<int>(N+1, 0));
    vector<vector<int> > sums(N+1,vector<int>(3,0));
    for (int i=0; i<=N; ++i){
        dp[0][i] = 1;
        sums[i][0] = 1; // i+j = f
    }

    for (int j=N-1; j>=0; --j){
        for (int i=1; i<=N-j; ++i){
            int dd=(i-1)+j;
            dp[i][j] = 1;
            
            dp[i][j] += -sums[dd][2]+MOD;
            dp[i][j] %= MOD;

            dp[i][j] += sums[dd][1]*(i-j-1) % MOD;
            dp[i][j] %= MOD;

            dp[i][j] += sums[dd][0]*(j+1)*i % MOD;
            dp[i][j] %= MOD;

            int d=i+j;
            sums[d][2] = (sums[d][2] + 2*sums[d][1] + sums[d][0]) % MOD;
            sums[d][1] = (sums[d][1] + sums[d][0]) % MOD;
            sums[d][0] = (sums[d][0] + dp[i][j]) % MOD;
        }
    }

    cout << dp[N][0] << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}