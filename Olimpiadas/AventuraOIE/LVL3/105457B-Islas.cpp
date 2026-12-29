#include <iostream>
#include <vector>
#include <map>

using namespace std;

#define pi pair<int,int>

// para m_i, si m_i > m_(i-1), m_(i+1) elimina una isla (la propia suya)
// si es menor que ambos, crea una isla al separar a los dos
// si es mayor que solo uno, no pasa nada ya que quita borde de una isla

bool solve(){
  int N, K; cin >> N >> K;
  if (!cin) return false;

  vector<int> a(1); cin >> a[0];
  for (int i=1; i<N; ++i){
    int m; cin >> m;
    if (m != a.back()) a.push_back(m); // evitamos iguales consecutivos
  }
  N = a.size();

  vector<int> h(K);
  for (int & x : h) cin >> x;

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

  int i=0, res=1;
  for (pi par : changes){
    int m = par.first, c = par.second;

    while (m > h[i]){
      ++i;
      cout << res;

      if (i == K){
        cout << '\n';
        return true;
      }
      cout << ' ';
    } 
    
    res += c;
  }

  if (i != K){
    while(i+1 < K){
      cout << res << ' ';
      ++i;
    }
    cout << res << '\n';
  }
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}