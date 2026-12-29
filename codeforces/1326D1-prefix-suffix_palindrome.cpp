#include <iostream>
#include <vector>

using namespace std;

bool isPalindrome(int l, int r, string str){
  while(l <= r){
    if (str[l] != str[r]) return false;

    ++l; --r;
  }

  return true;
}

void solve(){
  string str; cin >> str;
  int N = str.size();

  int ix=0;
  while(ix < N-1-ix && str[ix] == str[N-ix-1]) ++ix;

  int l = ix, r = N - ix - 1; // find a palindrome in [l,r] which is either a suffix or a prefix

  int mxL=-1, mxR=-1;
  for (int i=0; r-i >= l; ++i){
    if (isPalindrome(l, r-i, str)){
      mxL = r-i;
      break;
    }
  }

  for (int i=0; l+i <= r; ++i){
    if (isPalindrome(l+i, r, str)){
      mxR = l+i;
      break;
    }
  }

  for (int i=0; i<l; ++i){
    cout << str[i];
  }

  int szL = mxL - l + 1, szR = r - mxR + 1;
  if (szL >= szR && mxL != -1){
    for (int i=l; i<=mxL; ++i) cout << str[i];
  } else if (mxR != -1){
    for (int i=mxR; i<=r; ++i) cout << str[i];
  }

  for (int i=r+1; i<N; ++i){
    cout << str[i];
  }
  
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}