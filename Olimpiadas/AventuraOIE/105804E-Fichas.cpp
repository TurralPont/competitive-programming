#include <iostream>

using namespace std;

char ask(int d){
  cout << d << endl;

  char res; cin >> res;
  if (res == '-') exit(0);
  return res;
}

void solve(){
  int N, K; cin >> N >> K;

  if (N%2 == 0){
    ask(N/2); ask(N/2);
    return;
  }

  int m = N/2;
  char dir = ask(N/2);
  while(dir != '='){
    int d = m / 2 + (m % 2 != 0);

    dir = ask(max(d,1));
    m = m / 2;
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}