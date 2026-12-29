#include <iostream>
#include <vector>
#include <map>

using namespace std;

#define int long long

void solve(){
  int N, M; cin >> N >> M;

  map<int, vector<int> > rows; // according first element
  for (int i=0; i<N; ++i){
    vector<int> vec(M);
    for (int j=0; j<M; ++j){
      cin >> vec[j];
    }

    rows[vec[0]] = vec;
  }

  vector<vector<int> > cols(M, vector<int>(N));
  for (int i=0; i<M; ++i){
    for (int j=0; j<N; ++j){
      cin >> cols[i][j];
    }
  }

  for (int i=0; i<M; ++i){
    if (rows.count(cols[i][0])){

      for (int j=0; j<N; ++j){
        vector<int> actRow = rows[cols[i][j]];
        for (int n : actRow) cout << n << ' ';
        cout << '\n';
      }

      return;
    }
  }

  cout << "Maite\n";
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}