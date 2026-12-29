#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 3e18;

void solve(){
    int N, K; cin >> N >> K;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<vector<int> > dp(N+1, vector<int>(K+1, INF));
    dp[N] = vector<int>(K+1, 0);

    for (int i=N-1; i>=0; --i){
        for (int j=0; j<=K; ++j){
            int mn=a[i];
            for (int d=1; d<=j+1 && i+d<=N; ++d){
                mn = min(mn, a[i+d-1]);

                dp[i][j] = min(dp[i][j], dp[i+d][j-d+1] + mn*d);
            }
        }
    }

    cout << dp[0][K] << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}