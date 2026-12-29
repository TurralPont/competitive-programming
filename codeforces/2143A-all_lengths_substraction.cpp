#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  int pos;
  for (int i=0; i<N; ++i){
    if (a[i] == N){
      pos = i;
      break;
    }
  }

  int l=pos-1, r=pos+1;
  for (int i=N-1; i>=1; --i){
    int op1 = (l >= 0 ? a[l] : -1);
    int op2 = (r < N ? a[r] : -1);

    if (op1 == i){
      --l;
    } else if (op2 == i){
      ++r;
    } else {
      cout << "NO\n";
      return;
    }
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