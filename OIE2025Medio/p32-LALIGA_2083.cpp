#include <iostream>
#include <set>

using namespace std;

bool solve(){
  int N; cin >> N;
  if (N==0) return false;

  set<int> cromos;

  for (int i=0; i<N; ++i){
    int x; cin >> x;
    cromos.insert(x);
  }

  cout << cromos.size() << '\n';
  return true;
}

int main(){
  while (solve());
  return 0;
}