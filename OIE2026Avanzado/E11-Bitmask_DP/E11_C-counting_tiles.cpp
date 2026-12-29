#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int MOD = 1e9 + 7;

void solve(){
    int N, M; cin >> N >> M;
    int pt = (1 << N);

    vector<vector<vector<int> > > dp(M+1, vector<vector<int> >(N+1, vector<int>(pt, 0))); // maneras de ordenar el resto si tienes [1, i-1] lleno y la i como msk
    dp[M][0][0] = 1;
    for (int i=M-1; i>=0; --i){
        for (int msk=0; msk<pt; ++msk){
            dp[i][N][msk] = dp[i][N-1][msk] = dp[i+1][0][(pt-1) ^ msk];
        }

        for (int msk=pt-1; msk>=0; --msk){
            for (int j=N-2; j>=0; --j){
                if ((msk & (1 << j)) || (msk & (1 << (j+1)))){
                    dp[i][j][msk] = dp[i][j+1][msk];
                } else {
                    dp[i][j][msk] = (dp[i][j+2][msk | (1 << j) | (1 << (j+1))] + dp[i][j+1][msk]) % MOD;
                }
            }
        }
    }

    cout << dp[0][0][0] << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}