#include <iostream>
#include <vector>
#include <math.h>

using namespace std;

#define int long long

const int INF = 3e18;

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<int> prefSum(N+1, 0);
    for (int i=1; i<=N; ++i){
        prefSum[i] = prefSum[i-1] + a[i-1];
    }

    int K = sqrt(2*N); // K(K+1)/2 <= N <==> (K+1)^2 <= 2N <==> K <= sqrt(2N)-1
    vector<vector<int> > dp(N+1, vector<int>(K+1, 0)); 
    // dp[i][0] = INF
    for (int i=0; i<=N; ++i) dp[i][0] = INF;

    for (int i=N-1; i>=0; --i){
        for (int j=1; j<=K; ++j){
            dp[i][j] = dp[i+1][j];

            int ni = i+j;
            if (ni <= N){
                int sum = prefSum[ni]-prefSum[i];

                if (sum < dp[ni][j-1]) dp[i][j] = max(dp[i][j], sum);
            }
        }
    }

    for (int j=K; j>=0; --j){
        if (dp[0][j] > 0){
            cout << j << '\n';
            return;
        }
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}