#include <iostream>
#include <vector>

using namespace std;

void solve(){
  int N, R; cin >> N >> R;

  int complete = 0;
  int half=0;

  for (int i=0; i<N; ++i){
    int family; cin >> family;
    complete += family / 2;
    half += family % 2;
  } 
  int res = R - complete;
  if (res >= half){
    cout << complete*2 + half << '\n';
  } else {
    cout << complete*2 + res - (half - res) << '\n';
  }
}

int main(){
  int T; cin >> T;
  while (T--) solve();
  return 0;
}