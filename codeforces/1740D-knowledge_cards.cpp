#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define int long long

void solve(){
  int N, M, K; cin >> N >> M >> K;

  vector<int> a(K);
  for (int & x : a) cin >> x;

  int mx = K;  
  priority_queue<int> pq;

  int space = N*M-3; // hay que dejar una libre
  for (int n : a){
    if (space == 0){
      cout << "TIDAK\n";
      return;
    }
    --space;

    pq.push(n);
    while(pq.top() == mx){
      pq.pop();
      ++space;
      --mx;
    }
  }

  cout << "YA\n";
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}