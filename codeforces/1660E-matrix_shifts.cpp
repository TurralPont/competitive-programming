#include <iostream>
#include <vector>
#include <string>

using namespace std;

void solve(){
  int N; cin >> N;

  vector<string> a(N);
  for (int i=0; i<N; ++i){
    cin >> a[i];
  }

  vector<vector<bool> > visited(N, vector<bool>(N, false));

  int ones=0;
  int mx=0;
  for (int i=0; i<N; ++i){
    for (int j=0; j<N; ++j){
      if (a[i][j] == '0') continue;

      if (visited[i][j]) continue;
      visited[i][j] = true;

      int len=1;
      for (int k=1; k<N; ++k){
        int ni = (i+k)%N, nj = (j+k)%N;
        visited[ni][nj] = true;

        if (a[ni][nj] == '1') ++len;
      }
      ones += len;

      mx = max(mx, len);
    }
  } 

  cout << (N - mx) + (ones - mx) << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}