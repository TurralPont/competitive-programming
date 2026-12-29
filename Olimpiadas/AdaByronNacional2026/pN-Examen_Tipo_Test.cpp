#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

bool solve(){
    int N; cin >> N;
    if (N == 0) return false;

    vector<double> probs(N);
    for(double & x : probs) cin >> x;
    sort(probs.rbegin(), probs.rend());

    vector<vector<double> > dp(N+1, vector<double>(N+1, 0));
    dp[0][0] = 1;

    for (int i=1; i<=N; ++i){
        double x = probs[i-1]; 

        dp[i][0] = dp[i-1][0]*(1.0-x);
        for (int j=1; j<=N; ++j){
            dp[i][j] = dp[i-1][j]*(1.0-x) + dp[i-1][j-1]*x;
        }
    }

    double res=0;
    for (int i=1; i<=N; ++i){
        double ans=0;
        for (int j=0; j<=N; ++j){
            if (2*j - (i-j) >= N){
                ans += dp[i][j];
            }
        }
        res = max(res, ans);
    }

    cout << fixed << setprecision(9) << res << '\n';
    return true;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while(solve());
    return 0;
}