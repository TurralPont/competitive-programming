#include <iostream>
#include <set>

using namespace std;

#define int long long

void solve(){
  int A, B, L; cin >> A >> B >> L;

  if (L==0) {
    cout << "1\n";
    return;
  }

  set<int> solutions;
  for (int x=1; x<=L; x*=A){
    for (int y=1; y<=L; y*=B){
      if (L % (x*y) == 0){
        solutions.insert(L / (x*y));
      }
    }
  }
  
  cout << solutions.size() << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}