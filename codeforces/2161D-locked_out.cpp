#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long
#define pi pair<int,int>

void solve(){
    int N; cin >> N;

    vector<pi> arr(N);
    for (int i=0; i<N; ++i){
        int x; cin >> x;
        arr[i] = {x,-i};
    }
    sort(arr.begin(), arr.end());

    vector<int> dp(N); dp[0] = 1;
    vector<int> prefMaxBl(N); prefMaxBl[0] = 1; // prefMax
    vector<int> prefMax(N); prefMax[0] = 1;
    for (int i=1; i<N; ++i){
        auto [x, ix] = arr[i];
        int y = arr[i-1].first;

        int res=0;
        if (y == x){
            res = max(res, prefMaxBl[i-1]);
        }

        int j = -1 + (lower_bound(arr.begin(), arr.end(), pi(x-1, ix)) - arr.begin()); // 1,-0 2,-1
        if (j >= 0){
            res = max(res, prefMax[j]);
        }

        dp[i] = res+1;

        prefMax[i] = max(prefMax[i-1], dp[i]);
        if (y == x){
            prefMaxBl[i] = max(prefMaxBl[i-1], dp[i]);
        } else {
            prefMaxBl[i] = dp[i];
        }
        //cout << i << ": " << x << ' ' << ix << " -> " << dp[i] << ' ' << prefMax[i] << ' ' << prefMaxBl[i] << '\n';
    }

    int res=N;
    for (int i=0; i<N; ++i){
        res = min(res, N-dp[i]);
    }
    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}