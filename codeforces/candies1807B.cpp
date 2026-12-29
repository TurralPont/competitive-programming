#include <iostream>

using namespace std;

void solve(){
  int N; cin >> N;
  int pares=0;

  for (int i=0; i<N; ++i){
    int bag; cin >> bag;
    if (bag % 2 == 0) 
      pares += bag;
    else 
      pares -= bag;
  }

  cout << (pares > 0 ? "YES\n" : "NO\n");
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}