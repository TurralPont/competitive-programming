#include <iostream>
#include <string>

using namespace std;

void solve(){
  int N; cin >> N;
  string str; cin >> str;

  if (str[0] == '1' || str[N-1] == '1'){ // 1 OR ..... => win
    cout << "YES\n";
    return;
  }

  bool yes = false;
  for (int i=1; i+1<N-1; ++i){
    if (str[i] == '1' && str[i+1] == '1'){ // ...1 1... A-> ...1 OR 1... B-> AND/OR 1 OR 1 ... A-> AND/OR 1 OR 1 OR ... => win
      yes = true;
      break;
    }
  }
  
  cout << (yes ? "YES\n" : "NO\n");
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}