#include <iostream>
#include <vector>
#include <map>

using namespace std; // tank vs coughing baby (I reused some code for other problem)
// 2^(1/3) = a/b -> b^3 + b^3 = a^3 --> =/= --> a^n + b^n =/= c^n, n > 2 be like

#define int long long
#define pi pair<int,int>

bool solve(){
  int N; cin >> N;

  vector<int> a(1); cin >> a[0];
  for (int i=1; i<N; ++i){
    int m; cin >> m;
    if (m != a.back()) a.push_back(m); // evitamos iguales consecutivos
  }
  N = a.size();

  map<int,int> changes;
  for (int i=0; i<N; ++i){
    int m = a[i];
    int m1 = (i == 0 ? m : a[i-1]);
    int m2 = (i == N-1 ? m : a[i+1]);

    if (m >= m1 && m >= m2){
      changes[m] -= 1;
    } else if (m < m1 && m < m2){
      changes[m] += 1;
    } // else += 0
  }

  int i=0, prev=0, res=0, sum=1;
  for (pi par : changes){
    int m = par.first, c = par.second;

    res += (m-prev) * sum;
    
    sum += c;
    prev = m;
  }

  cout << res - 1 << '\n';
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}