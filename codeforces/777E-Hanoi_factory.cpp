#include <iostream>
#include <vector>
#include <algorithm>

using namespace std; // I liked this problem tbh

#define int long long
#define pi pair<int,int>
#define pii pair<int,pi>

struct Fenwick_Max {
  int N;
  vector<int> BIT;

  Fenwick_Max(int _N) : N(_N), BIT(_N, 0) {};

  void update(int pos, int val){
    while(pos < N){
      BIT[pos] = max(BIT[pos], val);

      pos = pos | (pos+1);
    }
  }

  int query(int pos){
    int res=0;
    while(pos >= 0){
      res = max(res, BIT[pos]);

      pos = (pos & (pos+1))-1;
    }

    return res;
  }
};

void solve(){
  int N; cin >> N;

  vector<pii> rings(N);
  for (pii & x : rings) cin >> x.second.first >> x.first >> x.second.second;
  sort(rings.begin(), rings.end());

  vector<int> b(N);
  for (int i=0; i<N; ++i){
    b[i] = rings[i].first;
  }

  Fenwick_Max BIT(N);

  int res = 0;
  vector<int> dp(N+1); // dp_i -> maximo si el ultimo anillo fue r_i
  for (int i=0; i<N; ++i){
    int a_i = rings[i].second.first, h_i = rings[i].second.second;

    int pos = upper_bound(b.begin(), b.begin()+i, a_i) - b.begin();
    pos = N - pos - 1; 

    dp[i] = h_i;
    if (pos >= 0){
      dp[i] += BIT.query(pos);
    }

    BIT.update(N-i-1, dp[i]);
    res = max(res, dp[i]);
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}