#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>

bool solve(){
  int N; cin >> N;
  if (N==0) return false;

  vector<pi> cajas(N);
  for (int i=0; i<N; i++){
    int num, cad; cin >> num >> cad;
    cajas[i] = pi(cad, num);
  }
  sort(cajas.begin(), cajas.end());

  int dias=0;

  for (int i=0; i<N; ++i){
    int pastillas = cajas[i].second, caduca = cajas[i].first;
    dias = min(dias+pastillas, caduca);
  }

  cout << dias << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}