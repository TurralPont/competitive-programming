#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 1e9;

void solve(){
  int N; cin >> N;

  vector<int> nums(N);
  for (int & x : nums) cin >> x;

  int minMoves = INF;
  for (int i=0; i<N && i<minMoves; ++i){
    int greaterR=0;
    for (int j=i+1; j<N; ++j){
      if (nums[j] > nums[i]) greaterR++;
    }

    minMoves = min(minMoves, greaterR + i);
  }

  cout << minMoves << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}