#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  vector<vector<int> > pos(N+1, vector<int>());
  for (int i=0; i<N; ++i){
    int n = a[i];
    pos[n].push_back(i);
  }

  vector<int> dp(N+1); dp[N] = 0;
  for (int i=N-1; i>=0; --i){
    int op1 = dp[i+1];

    int n = a[i];
    int it = lower_bound(pos[n].begin(), pos[n].end(), i) - pos[n].begin();
    int next = it + (n-1);

    if (next >= pos[n].size()){
      dp[i] = op1;
      continue;
    }

    int j = pos[n][next];

    int op2 = dp[j+1] + n;
    dp[i] = max(op1, op2);
  }

  cout << dp[0] << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}