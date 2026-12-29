#include <iostream>
#include <string>
#include <algorithm>
#include <set>

using namespace std;

void solve(){
  int N, M; cin >> N >> M;

  string s; cin >> s;

  set<int> indx;
  for (int i=0; i<M; ++i){
    int x; cin >> x;
    --x;
    indx.insert(x);
  }

  string c; cin >> c;
  sort(c.begin(), c.end());

  int i=0;
  for (int ix : indx){
    s[ix] = c[i];
    ++i;
  }

  cout << s << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}