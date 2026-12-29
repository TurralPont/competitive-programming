  #include <iostream>
  #include <vector>
  #include <algorithm>

  using namespace std;

  #define int long long

  void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;
    reverse(a.begin(), a.end());

    int ix=1;
    int res = 0;
    while(ix < N){
      if (a[ix] == a[0]){
        ++ix;
        continue;
      }

      ++res;
      ix *= 2; // operamos l = 0, k=ix~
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