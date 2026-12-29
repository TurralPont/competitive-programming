#include <iostream>
#include <vector>

using namespace std;

void solve(){
  int N, X; cin >> N >> X;

  if (N % X != 0){
    cout << "-1\n";
    return;
  }

  vector<int> res(N);
  for (int i=0; i<N; ++i){
    res[i] = i+1;
  }
  res[0] = X; res[N-1] = 1;

  if(N != X){
    res[X-1] = N; // simple solution 
  }
 
  int prev = X; // we make it lexicographically smaller
  for(int i=2*X; i<N; i+=X){
    if(res[prev-1]%i == 0 && (res[i-1]%prev) == 0){
      swap(res[prev-1], res[i-1]);
      prev = i;
    }
  }

  for (int n : res) cout << n << ' ';
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}