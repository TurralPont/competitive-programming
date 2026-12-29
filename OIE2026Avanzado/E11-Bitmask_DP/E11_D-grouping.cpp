#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
    int N; cin >> N;
    int pt = (1<<N);

    vector<vector<int> > a(N, vector<int>(N));
    for (int i=0; i<N; ++i){
        for (int j=0; j<N; ++j){
            cin >> a[i][j];
        }
    }

    vector<int> sum(pt,0);
    for (int m=0; m<pt; ++m){
        for (int i=0; i<N; ++i){
            if ((m & (1 << i)) == 0) continue;

            for (int j=i+1; j<N; ++j){
                if (m & (1 << j)){
                    sum[m] += a[i][j];
                }
            }
        }
    }

    vector<int> dp(pt, 0); // dp[m] = max(dp[i], dp[m ^ gr] + sum[gr]) where gr \subset m
    dp[0] = 0;
    for (int i=1; i < pt; ++i){
        for (int j=i; j>0; j = ((j-1) & i)){
            dp[i] = max(dp[i], dp[i ^ j] + sum[j]);
        }
    }

    cout << dp[pt-1] << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}