#include <iostream>
#include <vector>

using namespace std;

bool solve(){
  int N; cin >> N;
  if (!cin) return false;

  vector<int> rank(N);
  for (int & x : rank) cin >> x;

  int Q; cin >> Q;
  while(Q--){
    int C; cin >> C;

    int L=-2, R, M;

    int a=0, b=N-1, c;
    while(a <= b){
      c = (a+b) / 2;

      if (rank[c] > C){
        a = c+1;
      } else if (rank[c] < C){
        b = c-1;
      } else {
        L = a; R = b; M = c;
        break;
      }
    }

    if (L==-2){
      cout << "NO HAY\n";
      continue; 
    }

    b = M;
    while(b > 0 && rank[b-1] == C){
      b--;
      c = (a+b) / 2;

      if (rank[c] > C){
        a = c+1;
      } else {
        b = c;
      }
    }

    cout << b+1 << ' ';

    a = M; b = R;
    while(a+1 < N && rank[a+1] == C){
      a++;
      c = (a+b) / 2;

      if (rank[c] < C){
        b = c-1;
      } else {
        a = c;
      }
    }

    cout << a+1 << '\n';
  }

  cout << "---\n";
  return true;
}

int main(){
  while(solve());
  return 0;
}