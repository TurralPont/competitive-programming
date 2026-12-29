#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int sumTwo[9] = {0, 2,4,6,8,1,3,5,7};
const int sumThree[3] = {0, 6, 3};

void solve(){
  string num; cin >> num;

  int total = 0; 
  int two=0, three=0;

  for (char c : num){
    total += c - '0';
    if (c == '2') ++two;
    else if (c == '3') ++three;

    total %= 9;
  }
  two = min(two, 8);
  three = min(three, 2);

  // 3 -> suma 6 -> +6, 12=3, 9=0, +6... --> 0 (>=3), 3 (>=2), 6 (>=1
  // 2 -> suma 2 -> 2, 4, 6, 8, 0, ...

  if (total == 0){
    cout << "YES\n";
    return;
  }

  int nec = 9 - total;

  for (int i=0; i<=two; ++i){
    for (int j=0; j<=three; ++j){
      if ((sumTwo[i] + sumThree[j]) % 9 == nec){
        cout << "YES\n";
        return;
      }
    }
  }

  cout << "NO\n";
}

int main(){
  int T; cin >> T;
  while(T--) solve();
  return 0;
}