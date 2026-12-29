#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const int MAX = 100*100+1;

void solve(){
  int N; cin >> N; 

  vector<int> IF(N), EC(N);
  for (int & x : IF) cin >> x;
  for (int & x : EC) cin >> x;

  
  
  int S; cin >> S;
  while(S--){
    int O,K,I,E; cin >> O >> K >> I >> E;

    
  }
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}

/*
1
5
14 2 12 5 5
20 5 19 1 0
1
5 4 36 40
*/