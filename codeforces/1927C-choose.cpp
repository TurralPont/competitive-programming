#include <iostream>
#include <set>

using namespace std;

void solve(){
  int N, M, K; cin >> N >> M >> K;

  set<int> a, b;
  for (int i=0; i<N; ++i) {
    int x; cin >> x;
    a.insert(x);
  }
  for (int i=0; i<M; ++i) {
    int x; cin >> x;
    b.insert(x);
  }
  
  int first=0, second=0;
  for (int i=1; i<=K; ++i){
    bool x = a.count(i), y = b.count(i);

    if (!x && !y){
      cout << "NO\n";
      return;
    } else if (x){
      first++;
    } else if (y){
      second++;
    } 
  }

  if (first <= K/2 && second <= K/2){
    cout << "YES\n";
  } else {
    cout << "NO\n";
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}