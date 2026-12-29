#include <iostream>
#include <vector>
#include <queue>
#include <set>

using namespace std;

#define int long long

#define pi pair<int,int>
#define pii pair<int, pi>

vector<pi> func(vector<int> arr){
  int a=0, b=0, c=0;
  int ixA=-1, ixB=-1, ixC=-1;

  for (int i=0; i<arr.size(); ++i){
    if (arr[i] > a){
      c = b;
      b = a;
      a = arr[i];

      ixC = ixB;
      ixB = ixA;
      ixA = i;
    } else if (arr[i] > b){
      c = b;
      b = arr[i];

      ixC = ixB;
      ixB = i;
    } else if (arr[i] > c){
      c = arr[i];

      ixC = i;
    }
  }

  vector<pi> res;
  res.push_back(pi(a, ixA));
  res.push_back(pi(b, ixB));
  res.push_back(pi(c, ixC));

  return res;
}

void solve(){
  int N; cin >> N;
  vector<int> a(N), b(N), c(N);

  for (int & x : a) cin >> x;
  for (int & x : b) cin >> x;
  for (int & x : c) cin >> x;

  int total=0;

  vector<pi> A = func(a), B = func(b), C = func(c);
  for (int i=0; i<3; ++i){
    for (int j=0; j<3; ++j){
      for (int k=0; k<3; ++k){
        if (A[i].second != B[j].second && B[j].second != C[k].second && A[i].second != C[k].second){
          total = max(total, A[i].first+B[j].first+C[k].first);
        }
          
      }
    }
  }
  
  cout << total << '\n';
}

signed main(){
  int T; cin >> T;
  while (T--) solve();
  return 0;
}