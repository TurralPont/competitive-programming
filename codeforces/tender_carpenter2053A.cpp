#include <iostream>

using namespace std;

bool noDegenerado(int a, int b, int c=0){
  return (a + b < c && a + c < b && b + c < a) || (2*a > b && 2*b > a);
}

void solve(){
  int N; cin >> N;

  if (N==2){
    int a, b; cin >> a >> b;
    if (a < b) std::swap(a, b);

    cout << (b*2 > a ? "YES\n" : "NO\n");
    return;
  }

  int a, b, c; cin >> a >> b >> c;
  for (int i=3; i<N; ++i){
    if (noDegenerado(a,b,c)){
      for (int j=i; j<N; ++j){
        int n; cin >> n;
      }
      cout << "YES\n";
      return;
    } 

    a = b; b = c; cin >> c;
  }

  cout << (noDegenerado(a,b,c) || noDegenerado(b,c) ? "YES\n" : "NO\n");
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}