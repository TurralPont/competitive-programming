#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

bool solve(){
  int N; cin >> N;
  if (N == 0) return false;

  int res = 0;
  vector<string> hashes(N);
  for (string & x : hashes) cin >> x;
  sort(hashes.begin(), hashes.end());

  int prevLimit = 0;
  for (int i=0; i+1<N; ++i){
    int actual = 0;
    while(hashes[i][actual] == hashes[i+1][actual]){ // no prefix, so no out of limit
      ++actual;
    }
    
    res += max(prevLimit, actual+1);
    prevLimit = actual+1;
  }
  res += prevLimit; 

  cout << res << '\n';
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}