#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool solve(){
  int N; cin >> N;
  if (N==0) return false;

  vector<int> coches(N);
  for (int& x : coches) cin >> x;

  vector<int> tailLIS, tailLDS;
  vector<int>::iterator it;

  int res = 0;
  for (int i=N-1; i>=0; --i){
    int lenLIS, lenLDS; // LIS y LDS que se cruzan en coches[i]
    // secuencia bitonica

    // vamos hacia atras porque es mas facil ir añadiendo que quitando
    // y el primer coche que cojamos será el cruce de las secuencias

    // LIS y LDS en forma de <, siendo el pico coches[i],
    // luego una sube y la otra baja

    // La LIS se mete por un lado y la LDS por el contrario

    // metodo clasico O(N log N) para LIS y LDS

    it = lower_bound(tailLIS.begin(), tailLIS.end(), coches[i]);
    if (it == tailLIS.end()){
      tailLIS.push_back(coches[i]);
      lenLIS = tailLIS.size();
    } else {
      *it = coches[i];
      lenLIS = it - tailLIS.begin() + 1;
    }

    it = lower_bound(tailLDS.begin(), tailLDS.end(), -coches[i]);
    if (it == tailLDS.end()){
      tailLDS.push_back(-coches[i]);
      lenLDS = tailLDS.size();
    } else {
      *it = -coches[i];
      lenLDS = it - tailLDS.begin() + 1;
    }

    res = max(res, lenLIS + lenLDS - 1);
  }

  cout << res << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}