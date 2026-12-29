#include <iostream>
#include <vector>

using namespace std;

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  bool up = (a[1] >= a[0]);
  bool recta=true;
  for (int i=0; i+1<N; ++i){
    if (abs(a[i] - a[i+1]) <= 1){
      cout << "0\n";
      return;
    }

    bool dir = a[i+1] >= a[i];
    recta &= dir == up;
  }

  cout << (recta ? "-1\n" : "1\n");
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}