#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define xf first.first
#define yf first.second 
#define xs second.first 
#define ys second.second 

#define pi pair<int,int>
#define ppi pair<pi,pi>

void solve(){
  int N, M; cin >> N >> M;

  vector<string> tabla(N);
  for (string & str : tabla) cin >> str;

  if (tabla[0][0] == '1'){
    cout << "-1\n";
    return;
  }

  vector<ppi> res;
  for (int i=0; i<N; ++i){
    for (int j=M-1; j>0; --j){
      if (tabla[i][j] == '1'){
        res.push_back(ppi(pi(i, j-1), pi(i, j)));
      }
    }
  }

  for (int i=N-1; i>0; --i){
    if (tabla[i][0] == '1'){
      res.push_back(ppi(pi(i-1, 0), pi(i, 0)));
    }
  }

  cout << res.size() << '\n';
  for (ppi par : res){
    cout << par.xf + 1 << ' ' << par.yf + 1 << ' ' << par.xs + 1 << ' ' << par.ys + 1 << '\n';
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}