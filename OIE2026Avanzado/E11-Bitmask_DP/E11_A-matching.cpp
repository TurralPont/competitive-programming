#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9+7;

void solve(){
    int N; cin >> N;
    int pt = (1<<N);

    vector<vector<int> > a(N, vector<int>(N));
    for (vector<int> & vec : a){
        for (int & x : vec){
            cin >> x;
        }
    }

    vector<vector<int> > masks(N+1);
    for (int i=0; i<pt; ++i){
        masks[(int)__builtin_popcount(i)].push_back(i);
    }
    vector<vector<int> > dp(N+1, vector<int>(pt, 0));
    dp[0][0] = 1;
    for (int i=1; i<=N; ++i){
        for (int m : masks[i]){
            for (int j=0; j<N; ++j){
                if (!a[i-1][j] || ((m & (1<<j)) == 0)) continue;
                
                dp[i][m] += dp[i-1][m - (1 << j)];
                dp[i][m] %= MOD;
            }
        }
    }
    
    cout << dp[N][pt-1] % MOD << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}