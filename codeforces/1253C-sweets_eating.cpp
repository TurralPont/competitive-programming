#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

void solve(){
    int N, M; cin >> N >> M;

    vector<int> a(N);
    for (int & x : a) cin >> x;
    sort(a.begin(), a.end());

    vector<int> prefixSum(N+1, 0);
    for (int i=1; i<=N; ++i){
        prefixSum[i] = prefixSum[i-1] + a[i-1];
    }

    vector<int> dp(N);
    for (int i=0; i<M; ++i){
        dp[i] = prefixSum[i+1];

        for (int j=i+M; j<N; j += M){
            dp[j] = dp[j-M] + prefixSum[j+1];
        }
    }

    for (int n : dp) cout << n << ' ';
    cout << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}