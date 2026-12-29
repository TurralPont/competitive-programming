#include <iostream>
#include <vector>
#include <stack>

using namespace std;

bool solve(){
  int N; cin >> N;
  if (N==0) return false;

  vector<int> vagones(N);
  for (int & x : vagones) cin >> x;

  stack<int> estacion;
  int ix = 1;
  for (int i=0; i<N; ++i){
    while ((estacion.empty() || estacion.top() != vagones[i]) && ix <= N) {
      estacion.push(ix);
      ++ix;
    }
    
    if (estacion.empty() || estacion.top() != vagones[i]){
      cout << "NO\n";
      return true;
    } 
    estacion.pop();
  }
  
  cout << "SI\n";
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}