#include <iostream>
#include <vector>
#include <stack>

using namespace std;

#define int long long // code dirtier than my dog

void solve(){
  int N; cin >> N;

  vector<int> c(N);
  for (int & x : c) cin >> x;

  stack<int> pend;
  vector<int> counts; counts.push_back(0);
  int res = 0; // res y seguidos (((---)(---)(----) + ))) 3 --> (---------) 1

  for (int i=0; i<N; ++i){
    if (i % 2 == 0){
      pend.push(c[i]);
      continue;
    } 

    int nw = c[i];
    while(nw > 0){
      if (pend.empty()){
        if (!counts.empty()){
          int bck = counts.back();
          res += (bck-1)*bck/2;
          counts.clear();
        }
        
        break;
      }

      int tp = pend.top(); pend.pop();
      if (tp == nw) {
        if (counts.empty()) counts.push_back(0);
        counts.back()++;
      } else if (tp < nw) {
        if (counts.empty()) counts.push_back(0);
        int bck = counts.back()+1;
        res += (bck-1)*bck/2;
        counts.pop_back();
      } else if (tp > nw){
        counts.push_back(1);
      }

      if (tp >= nw){
        res += nw;

        if (tp != nw) pend.push(tp - nw);
        break;
      } else {
        res += tp;
        nw -= tp;
      }
    }
  } 
  for (int n : counts){
    res += n*(n-1)/2;
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}