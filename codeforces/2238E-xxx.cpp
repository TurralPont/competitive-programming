#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

#define int long long

// F -> +1; T = -1;
// cost = #F - max(0, mx_subarray_sum) 

// we minimize that sum while maximizing F's
// Kadane's algorithm like (thank you Chususe)

// dp returns #F, parameters are from kadanes

void solve() {
    int N; cin >> N;
    string s; cin >> s;

    vector<vector<int>> dp(N+2, vector<int>(N+1, -1));
    dp[1][0] = 0;

    for (int i=0; i<N; i++) {
        vector<vector<int>> nwDp(N+2, vector<int>(N+1, -1));

        for (int ji = 0; ji <= N+1; ji++) {
            for (int k = 0; k <= N; k++) {
                if (dp[ji][k] < 0) continue;

                int j = ji - 1, f = dp[ji][k];
                int l = (s[i] == 'F') ? 1 : -1;
                int r = (s[i] == 'T') ? -1 : 1;

                for (int val = l; val <= r; val += 2) {
                    int nj = max(0LL, j) + val; // C++ pls dont make me put LL
                    int nk = max(k, nj);
                    int nf = f + (val == 1);

                    nwDp[nj+1][nk] = max(nwDp[nj+1][nk], nf);
                }
            }
        }
        
        dp = nwDp;
    }

    int ans = 0;
    for (int ji = 0; ji <= N+1; ji++){
        for (int k = 0; k <= N; k++){
            if (dp[ji][k] >= 0) ans = max(ans, dp[ji][k] - k);
        }
    }
        
    cout << ans << '\n';
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
} // trunk