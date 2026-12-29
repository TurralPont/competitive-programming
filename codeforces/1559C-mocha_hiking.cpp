#include <iostream>
#include <vector>

using namespace std;

void solve(){
  int N; cin >> N;
  vector<bool> toFinal(N+1);
  for (int i=1; i<=N; ++i) {
    int x; cin >> x;
    if (x==0) toFinal[i] = true;
    else toFinal[i] = false;
  }

  if (toFinal[N]){
    cout << 1;
    for (int i=2; i<=N+1; ++i){
      cout << ' ' << i; 
    }
    cout << '\n';
    return;
  }

  if (!toFinal[1]){
    cout << N+1;
    for (int i=1; i<=N; ++i){
      cout << ' ' << i; 
    }
    cout << '\n';
    return;
  }

  int jump=-1;
  bool prev = toFinal[1];
  for (int i=2; i<=N; ++i){
    if (prev && !toFinal[i]){
      jump=i-1;
      break;
    }
  }

  if (jump == -1){
    cout << "-1\n";
    return;
  }

  for (int i=1; i<N; ++i){
    cout << i << ' '; 
    if (jump == i) cout << N+1 << ' '; 
  }
  cout << N << '\n';
  return;
}

int main(){
  int T; cin >> T;
  while(T--) solve();
  return 0;
}