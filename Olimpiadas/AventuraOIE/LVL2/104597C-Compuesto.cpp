#include <iostream>

using namespace std;

void solve(){
  int N; cin >> N;

  // nobody likes 1
  for (int i=0; i<N; ++i){
    cout << 3 + 2*i << ' ';
  }
  cout << '\n';
}

int main(){
  solve();
  return 0;
}