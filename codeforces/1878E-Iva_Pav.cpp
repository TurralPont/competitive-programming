#include <iostream>
#include <vector>

using namespace std;

int f(int l, int r, vector<vector<int> > & bitApp){
  int res = 0;
  for (int i=0; i<32; ++i){
    int bit = 1 << i;
    res += bit * (bitApp[r+1][i] - bitApp[l][i] == r - l + 1);
  }

  return res;
}

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  vector<vector<int> > bitApp(N+1, vector<int>(32, 0));
  for (int i=0; i<32; ++i){
    int bit = 1 << i;

    for (int j=1; j<N+1; ++j){
      bitApp[j][i] = bitApp[j-1][i] + ((a[j-1] & bit) > 0);
    }
  }

  int Q; cin >> Q;
  while(Q--){
    int L, K; cin >> L >> K;
    --L;

    if (a[L] < K){
      cout << "-1 ";
      continue;
    }

    int l = L, r = N, mid;
    while(l+1 < r){
      mid = (l+r) / 2;

      if (f(L, mid, bitApp) >= K){
        l = mid;
      } else {
        r = mid;
      }
    }
    cout << l+1 << ' ';
  }
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}