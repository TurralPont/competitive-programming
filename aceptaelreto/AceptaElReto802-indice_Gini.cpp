#include <iostream>
#include <vector>
#include <queue>

using namespace std;

#define int long long

bool solve(){
  int N, K; cin >> N >> K;
  if (N == 0 && K == 0) return false;
  K = min(N, K);

  priority_queue<int, vector<int>, greater<int> > pq;
  int total = 0;

  for (int i=0; i<N; ++i){
    int money; cin >> money;
    total += money;

    pq.push(money);
    if (pq.size() > K) pq.pop();
  }

  int richest = 0;
  while(!pq.empty()) {
    richest += pq.top();
    pq.pop();
  }

  cout << total << ' ' << richest << '\n';
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}