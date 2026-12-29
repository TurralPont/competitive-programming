#include <iostream>
#include <string>

using namespace std;

void solve(){
  int N; cin >> N;
  string str; cin >> str;

  int total=0;
  int prev='0';
  for (char c : str){
    if (c == prev) total += 1;
    else total += 2;

    prev = c;
  }

  int stage=0;
  for (char c : str){
    if (stage == 0 && c == '1') ++stage; 
    else if (stage == 1 && c == '0') ++stage;
    else if (stage == 2 && c == '1') ++stage;

    if (stage == 3) break;
  }

  cout << total - (stage - 1) * (stage > 1) << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}