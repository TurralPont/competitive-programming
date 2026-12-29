#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve(){
  int M, N; cin >> M >> N;
  vector<int> cookies(M, -1);

  for (int i=0; i<N; ++i){
    int type, time; cin >> type >> time;
    cookies[type-1] = max(cookies[type-1], time);
  }

  sort(cookies.begin(), cookies.end());
  int total = 1;
  int t = 1;
  for (int i=1; i<M; ++i){
    if (cookies[i] >= t) {
      total++;
      t = t + total;
    }
  }

  cout << total << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}