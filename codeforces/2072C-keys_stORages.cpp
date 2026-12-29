#include <iostream>

using namespace std;

void solve(){
  int N, X; cin >> N >> X;
  
  int actual = 0;
  for (int i=0; i<N-1; ++i){

    if (i & (~X)){ // ó i & X == i
      cout << (X ^ actual) << ' '; // tambien se puede X y ya pero pero
      for (int j=i+1; j<N; ++j){
        cout << "0 "; // algo que no cambie
      }
      cout << '\n';
      return;
    }

    actual |= i;
    cout << i << ' ';
  }

  cout << (((actual | (N-1)) == X) ? N-1 : (X ^ actual)) << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}