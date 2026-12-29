#include <iostream>
#include <vector>

using namespace std;

const int INF = 1e9+1;

bool solve(){
    int N, K; cin >> N >> K;
    if (N==0 && K==0) return false;

    vector<int> a(N);
    for (int & t : a) cin >> t;

    vector<int> dp(N+1); dp[N] = 0;
    for (int i=N-1; i>=0; --i){
        int res=INF;
        int mx=a[i];
        
        for (int j=1; j<=K && i+j<=N; ++j){
            mx = max(mx, a[i+j-1]);
            res = min(res, mx+dp[i+j]);
        }
        dp[i] = res;
    }

    cout << dp[0] << '\n';
    return true;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while (solve());
    return 0;
}