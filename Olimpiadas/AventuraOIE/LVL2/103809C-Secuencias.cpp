#include <iostream>
#include <vector>

using namespace std;

const int INF = 1e9;

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  vector<int> total1(N,0), total2(N,0); 
  // escogemos el punto de cambio de sentido, 
  // puede ser subir-bajar o bajar-subir

  int sum=0;
  for (int i=1; i<N; ++i){
    if (a[i-1] > a[i]) sum++;
    total1[i] += sum;
  }

  sum = 0;
  for (int i=N-2; i>=0; --i){
    if (a[i+1] > a[i]) sum++;
    total1[i] += sum;
  }

  sum=0;
  for (int i=1; i<N; ++i){
    if (-a[i-1] > -a[i]) sum++;
    total2[i] += sum;
  }

  sum = 0;
  for (int i=N-2; i>=0; --i){
    if (-a[i+1] > -a[i]) sum++;
    total2[i] += sum;
  }

  int res = INF;
  for (int s : total1){
    res = min(res, s);
  }
  for (int s : total2){
    res = min(res, s);
  }

  cout << res << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}