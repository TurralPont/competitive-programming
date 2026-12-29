
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define int long long

const int MOD = 998244353; // 1e9+7 supremacy

vector<int> getView(vector<int> & a, bool dir){
    int N = a.size();

    vector<int> v;
    int prev = 0;

    for (int i=0; i<N; ++i){
        int idx = (dir ? N-1-i : i);
        int x = a[idx];

        if (v.empty() || x > prev){
            v.push_back(x);
            prev = x;
        }
    }

    return v;
}

vector<int> getDp(vector<int> & a, vector<int> & v, int mx, bool dir){
    int N = a.size(), M = v.size();

    vector<vector<int> > dp(N+1, vector<int>(M+1, 0));
    vector<int> res(N, 0);

    for (int i=0; i<=N; ++i) dp[i][0] = 1;

    for (int i=1; i<=N; ++i){
        int idx = dir ? N-i : i-1;
        int x = a[idx];

        if (x == mx) res[idx] = dp[i-1][M-1];

        for (int j=1; j<=M; ++j){
            dp[i][j] = dp[i-1][j];

            if (x <= v[j-1]) dp[i][j] = (dp[i][j] + dp[i-1][j]) % MOD;
            if (x == v[j-1]) dp[i][j] = (dp[i][j] + dp[i-1][j-1]) % MOD;
        }
    }

    return res;
}

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    int mx = *max_element(a.begin(), a.end()); // python vibes inveded me (everything is alr done)
    vector<int> lv = getView(a, false), rv = getView(a, true);
    vector<int> dpL = getDp(a, lv, mx, false), dpR = getDp(a, rv, mx, true);

    int res = 0, sumLeft = 0;
    for (int i=0; i<N; ++i){
        if (a[i] == mx){
            res = (res + (sumLeft + dpL[i]) * dpR[i]) % MOD;
            sumLeft = (2 * sumLeft + dpL[i]) % MOD;
        } else {
            sumLeft = 2 * sumLeft % MOD; // random buiding bro is not part of the team how andorra feels
        }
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
