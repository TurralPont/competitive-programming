#include <iostream>
#include <vector>

using namespace std;

void solve(){
  int N; cin >> N;

  vector<int> a(N), b(N);
  for (int & x : a) cin >> x;
  for (int & x : b) cin >> x;

  if (a.back() == b.back()){
    cout << N << '\n';
    return;
  }
  
  vector<bool> app(N+1, false);
  for (int i=N-2; i>=0; --i){
    bool valid = a[i] == b[i];
    valid |= a[i] == a[i+1] || b[i] == b[i+1];
    valid |= app[a[i]] || app[b[i]];

    if (valid){
      cout << i+1 << '\n';
      return;
    }
    
    app[a[i+1]] = app[b[i+1]] = true;
  }

  cout << "0\n";
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}