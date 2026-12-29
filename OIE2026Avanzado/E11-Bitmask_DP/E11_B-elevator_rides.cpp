#include <iostream>
#include <vector>

using namespace std;

#define int long long
#define pi pair<int,int>

const int INF = 3e18;

pi better(pi a, pi b){
    if (a.first < b.first || (a.first == b.first && a.second < b.second)){
        return a;
    }
    return b;
}

void solve(){
    int N, X;  cin >> N >> X;

    int pt = (1 << N);

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<pi> dp(pt, pi(INF, INF));
    dp[0] = pi(0, 0);

    for (int msk = 0; msk < pt; ++msk){
        if (dp[msk].first == INF) continue;

        for (int k = 0; k < N; ++k){
            if (msk & (1 << k)) continue;

            int nxt = msk + (1 << k);

            if (dp[msk].second + a[k] <= X){
                dp[nxt] = better(dp[nxt], pi(dp[msk].first, dp[msk].second + a[k]));
            } else {
                dp[nxt] = better(dp[nxt], pi(dp[msk].first + 1, a[k]));
            }
        }
    }

    cout << dp[pt - 1].first + (dp[pt - 1].second > 0) << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}