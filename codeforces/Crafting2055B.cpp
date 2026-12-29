#include <iostream>
#include <vector>

using namespace std;

const int INF = 1e9+1;

void solve(){
  int N; cin >> N;
  vector<int> materiales(N);
  for (int & x : materiales) cin >> x;

  int porDebajo=-1, minArriba=INF;

  for (int i=0; i<N; ++i){
    int necesarios; cin >> necesarios;
    if (materiales[i] - necesarios < 0){
      if (porDebajo != -1){
        for (int j=i+1; j<N; ++j){
          int n; cin >> n;
        }

        cout << "NO\n";
        return;
      } else {
        porDebajo = necesarios - materiales[i];
      }
    } else {
      minArriba = min(minArriba, materiales[i] - necesarios);
    }
  }

  cout << (porDebajo <= minArriba ? "YES\n" : "NO\n");
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}