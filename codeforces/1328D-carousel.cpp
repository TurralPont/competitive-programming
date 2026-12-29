#include <iostream>
#include <vector>

using namespace std;

void solve(){
  int N; cin >> N;

  vector<int> a(N);
  for (int & x : a) cin >> x;

  bool allEqual=true;
  for (int i=0; i+1<N; ++i){
    if (a[i] != a[i+1]){
      allEqual=false;
      break;
    }
  }

  if (allEqual){
    cout << "1\n";
    for (int i=0; i<N; ++i) cout << "1 ";
    cout << '\n';

    return;
  }

  bool allDiff=true;
  for (int i=0; i+1<N; ++i){
    if (a[i] == a[i+1]){
      allDiff=false;
      break;
    }
  }
  allDiff &= a[N-1] != a[0];

  if (allDiff && N%2 == 1){
    cout << "3\n";
    for (int i=0; i<N-1; ++i){
      cout << (i % 2 == 0 ? '1' : '2') << ' ';
    }
    cout << "3\n";
    return;
  } else if (allDiff){
    cout << "2\n";
    for (int i=0; i<N; ++i){
      cout << (i % 2 == 0 ? '1' : '2') << ' ';
    }
    cout << '\n';
    return;
  }

  cout << "2\n";
  vector<int> col(N);
  col[0] = 1; 
  int prev = 0;

  int l=N-1;
  for (int i=1; i<N; ++i){
    if (a[i] == a[i-1]) {
      l=i;
      break;
    }
    prev ^= 1;
    col[i] = prev+1;
  }

  int r=0;
  prev = 0;
  a.push_back(a[0]);
  for (int i=N-1; i>0; --i){
    if (a[i] == a[i+1]) {
      r=i;
      break;
    }
    prev ^= 1;
    col[i] = prev+1;
  }

  prev = (col[l-1]-1)^1;
  for (int i=l; i<=r; ++i){
    col[i] = prev+1;
    prev ^= a[i] != a[i+1];
  }

  for (int k : col) cout << k << ' ';
  cout << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);
  
  int T; cin >> T;
  while(T--) solve();
  return 0;
}