#include <iostream>

using namespace std;

int main(){
  int T; cin >> T;
  while(T--){
    int r, c; cin >> r >> c;
    if (r>1) {
      for (int i=0; i<c; ++i) cout << '#'; 
      cout << '\n';
    }
    for (int i=2; i<r; ++i) cout << "#\n";
    for (int i=0; i<c; ++i) cout << '#';
    cout << "AMA\n";
  }
  return 0;
}