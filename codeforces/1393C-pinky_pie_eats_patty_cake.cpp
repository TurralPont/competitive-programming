#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <unordered_map>

using namespace std;

#define int long long
#define pi pair<int,int>

bool isPossible(int D, int N, priority_queue<pi> pq){
  unordered_map<int,int> last;

  if (D==0) return pq.top().first != 1;

  vector<pi> timeOut(N, pi(-1,-1));
  for (int i=0; i<N; ++i){
    if (timeOut[i].first != -1){
      pq.push(timeOut[i]);
    }

    if (pq.empty()){
      return false;
    }

    int x = pq.top().second, t = pq.top().first;
    pq.pop();

    if (t > 1) {
      if (i+D+1 >= N) return false;
      
      timeOut[i+D+1] = pi(t-1, x);
    }
  }

  return true;
}

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;
  sort(a.begin(), a.end());

  priority_queue<pi> pq;
  for (int i=0; i<N;){
    int act=0, x = a[i];

    while (i < N && a[i] == x){
      ++act;
      ++i;
    }

    pq.push(pi(act, x));
  }

  int l=0, r = N, mid;
  while (l+1 < r){
    mid = (l+r)/2;

    if (isPossible(mid, N, pq)){
      l = mid;
    } else {
      r = mid;
    }
  }

  cout << l << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}