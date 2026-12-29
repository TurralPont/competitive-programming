#include <iostream>
#include <vector>

using namespace std;

const int INF = 1e9;

void solve(){
    int N, K; cin >> N >> K;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<int> mult(N, 1);
    int ix=0;
    while (ix < N && a[ix] == 0) ++ix;

    while (ix < N){
        int v = a[ix], j = ix;

        ++ix;
        while (ix < N && a[ix] <= v){
            mult[j]++;
            a[ix] = 0;
            ++ix;
        }
    }

    vector<vector<int> > dp(K+1, vector<int>(K+1, -INF)); // dp i j -> i card left, j max
    dp[K][0] = 0;
    int prev=0;
    for (int k=0; k<N; ++k){
        if (a[k] == 0) continue;

        vector<int> mxPref(K+1, 0);
        for (int i=0; i<=K; ++i){
            for (int r=0; r<=prev; ++r){
                mxPref[i] = max(mxPref[i], dp[i][r]);
            }
        }

        for (int i=0; i<=K; ++i){
            for (int j=K; j>=0; --j){
                if (j > a[k] || i+j > K) continue;

                dp[i][j] = max(dp[i][j], mxPref[i+j]);
                dp[i][j] += j * mult[k];
            }
        }
        prev = a[k];
    }

    int res=0;
    for (int i=0; i<=K; ++i){
        for (int j=0; j<=K; ++j){
            res = max(res, dp[i][j]);
        }
    }
    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}