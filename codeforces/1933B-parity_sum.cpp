#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

#define int long long

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  if (N==1){
    cout << "0\n";
    return;
  }

  vector<int> even;

  int mxOdd=-1;
  for (int x : a){
    if (x % 2 == 0){
      even.push_back(x);
    } else {
      mxOdd = max(mxOdd, x);
    }
  }
  sort(even.begin(), even.end());

  if (even.empty() || mxOdd == -1){
    cout << "0\n";
    return;
  }

  int res = even.size();
  for (int n : even){
    if (n > mxOdd){
      ++res;
      break;
    } 

    mxOdd += n;
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}

// 8 3 2 2