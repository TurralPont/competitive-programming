#include <iostream>
#include <vector>
#include <string>

using namespace std;

int askRange(int l, int r){
  cout << "? " << r - l + 1;
  for (int i=l; i<=r; ++i){
    cout << ' ' << i;
  }
  cout << '\n' << flush;

  int res; cin >> res;
  return res;
} 

string askPair(int a, int b, int op, int cl){ // ()(?(?: ()()()-6, ()((((-1, ()()((-3, ()((()-2
  cout << "? 6 " << op << ' ' << cl << ' ' << op << ' ' << a << ' ' << op << ' ' << b << '\n' << flush;

  int res; cin >> res;
  if (res == 6){
    return "))";
  } else if (res == 1){
    return "((";
  } else if (res == 3){
    return ")(";
  } else if (res == 2){
    return "()";
  }
  return "";
}

void solve(){
  int N; cin >> N;

  int op, cl;
  if (askRange(1, N) == 0){
    cl = 1;
    op = N;
  } else {
    int l = 1, r = N, mid;
    while(l < r){
      mid = (l+r)/2;

      int ansL = askRange(l, mid), ansR = askRange(mid+1, r);
      if (ansL == 0 && ansR == 0){
        op = mid;
        cl = mid+1;
        break;
      } else if (ansL > 0){
        r = mid;
      } else {
        l = mid+1;
      }
    }
  }

  string ans;
  for (int i=1; i<N; i+=2){
    ans += askPair(i, i+1, op, cl);
  }
  if (N % 2 != 0){
    ans += askPair(N-1, N, op, cl)[1];
  }
  cout << "! " << ans << '\n' << flush;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}