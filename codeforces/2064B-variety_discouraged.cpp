#include <iostream>
#include <vector>
#include <map>

using namespace std;

void solve(){
  int N; cin >> N;

  map<int, int> times;
  vector<int> vec(N);

  for (int i=0; i<N; ++i){
    cin >> vec[i];
    times[vec[i]]++;
  }

  int L=0, R=-1;
  int l=0, r=-1;
  for (int i=0; i<N; ++i){
    if(times[vec[i]] != 1){
      r = i-1;
      if (r-l > R-L){
        L = l;
        R = r;
      }
      l = i+1;
    } 
  }

  r = N-1;
  if (r-l > R-L){
    L = l;
    R = r;
  }

  if (R == -1){
    cout << "0\n";
  } else {
    cout << L+1 << ' ' << R+1 << '\n';
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}