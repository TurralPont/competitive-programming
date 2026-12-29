#include <iostream>
#include <vector>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  int prevChild=1, actualChild=0;
  int i=1, res = 0;
  while(i < N){
    int j=i+1;
    while(j < N && a[j-1] < a[j]) ++j;
    actualChild += j - i;
    prevChild--;

    if (prevChild == 0){
      ++res;
      prevChild = actualChild;
      actualChild = 0;
    }

    i=j;
  }
  if (actualChild > 0) ++res;

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}