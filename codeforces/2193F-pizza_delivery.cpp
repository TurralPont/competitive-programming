#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

#define int long long
#define pi pair<int,int>

const int INF = 3e18;

int absll(int v){
    return (v < 0 ? -v : v);
}

void solve(){
    int N, Ax, Ay, Bx, By; cin >> N >> Ax >> Ay >> Bx >> By;

    vector<int> xi(N), yi(N);
    for (int i = 0; i < N; ++i) cin >> xi[i];
    for (int i = 0; i < N; ++i) cin >> yi[i];

    map<int, pi> mp;
    for (int i = 0; i < N; ++i){
        int x = xi[i], y = yi[i];
        if (!mp.count(x)) {
            mp[x] = {y, y};
        } else {
            mp[x].first = min(mp[x].first, y);
            mp[x].second = max(mp[x].second, y);
        }
    }

    mp[Ax] = {Ay, Ay};
    mp[Bx] = {By, By};

    vector<int> vx;
    vector<pi> interval;
    for (auto &it : mp){
        vx.push_back(it.first);
        interval.push_back(it.second); 
    }

    int M = (int)vx.size();
    vector<vector<int>> dp(M, vector<int>(2, INF));
    dp[0][0] = 0;
    dp[0][1] = 0;

    for (int i = 0; i+1 < M; ++i){
        int dx = vx[i+1] - vx[i];
        int top = interval[i+1].first;
        int bottom = interval[i+1].second;
        int dy = bottom - top;

        for (int s = 0; s < 2; ++s){
            if (dp[i][s] == INF) continue;
            int start = (s==0 ? interval[i].first : interval[i].second);

            int distOp1 = min(absll(start - bottom) + dy, absll(start - top) + 2*dy );
            int op1 = dp[i][s] + dx + distOp1;
            if (op1 < dp[i+1][0]) dp[i+1][0] = op1;

            int distOp2 = min(absll(start - top) + dy, absll(start - bottom) + 2*dy );
            int op2 = dp[i][s] + dx + distOp2;
            if (op2 < dp[i+1][1]) dp[i+1][1] = op2;
        }
    }

    int ans = min(dp[M-1][0], dp[M-1][1]);
    cout << ans << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}
