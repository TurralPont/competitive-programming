#include <iostream>
#include <vector>

using namespace std;

int log2(int n){
  if (n == 0) return 31;
  
  int res=0;
  while (n % 2 == 0){
    ++res;
    n/=2;
  }
  return res;
}

void solve(){
  int N; cin >> N;

  vector<int> a(N), b(N);
  for (int & x : a) cin >> x;
  for (int & x : b) cin >> x;

  int mod=-1;
  for (int i=0; i<N; ++i){
    if (a[i] == 0 && b[i] == 0) continue;

    int la=log2(a[i]), lb = log2(b[i]);

    int actual;
    if (la > lb){
      actual = 0;
    } else if (la == lb){
      actual = 1;
    } else {
      actual = 2;
    }

    if (mod != -1 && mod != actual){
      cout << "NO\n";
      return;
    }
    mod = actual;
  }
  cout << "YES\n";
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}