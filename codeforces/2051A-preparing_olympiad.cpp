#include <iostream>
#include <vector>

using namespace std;

void solve(){
  int N; cin >> N;

  vector<int> a(N), b(N);
  for (int & x : a) cin >> x;
  for (int & x : b) cin >> x; b.push_back(0);

  int mxM=0; // maximizamos problemas de M 
  for (int i=0; i<N; ++i){
    int dif = a[i] - b[i+1];

    if (dif >= 0){
      mxM+=dif;
    } 
  }

  cout << mxM << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}