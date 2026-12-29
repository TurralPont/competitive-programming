#include <iostream>
#include <vector>

using namespace std;

bool solve(){
  int N; cin >> N;
  if (N==0) return false;

  int ans = N*(N+1)/2;
  for (int i=0; i<N-1; ++i){
    int x; cin >> x;
    ans-=x;
  }

  cout << ans << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}