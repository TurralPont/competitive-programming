#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define int long long

void solve(){
  int N, M; cin >> N >> M;
  --M;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  int res = 0;

  priority_queue<int> pq;
  int sum = 0;
  for (int i=M+1; i<N; ++i){
    if (a[i] < 0) pq.push(-a[i]);
    sum += a[i];

    while(sum < 0 && !pq.empty()){
      ++res;
      sum += 2*pq.top();
      pq.pop();
    }
  }

  while(!pq.empty()) pq.pop();
  sum = 0;
  for (int i=M; i>0; --i){
    if (a[i] > 0) pq.push(a[i]);
    sum += a[i];

    while(sum > 0 && !pq.empty()){
      ++res;
      sum -= 2*pq.top();
      pq.pop();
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