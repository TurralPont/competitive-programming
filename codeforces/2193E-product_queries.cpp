#include <iostream>
#include <vector>
#include <set>
#include <queue>

using namespace std;

#define int long long

void solve(){
    int N; cin >> N;

    set<int> nums;
    for (int i=0; i<N; ++i){
        int x; cin >> x;
        nums.insert(x);
    }

    vector<int> dp(N+1, -1);

    queue<int> pq;
    for (int p : nums){
        pq.push(p);
        dp[p] = 1;
    }

    if (nums.count(1)) nums.erase(1);

    while (!pq.empty()){
        int u = pq.front(); pq.pop();

        for (int p : nums){
            int v = p*u;
            if (v > N) break;

            if (dp[v] == -1){
                dp[v] = dp[u]+1;
                pq.push(v);
            }
        }
    }

    for (int i=1; i<=N; ++i) cout << dp[i] << ' ';
    cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}