#include <iostream>
#include <string>

using namespace std;

void solve(){
  string num; cin >> num;

  if (num.size() != 9){
    cout << "otros\n";
    return;
  }

  if (num[0] == '6' || num[0] == '7'){
    cout << "movil\n";
    return;
  }

  if (num[0] != '9' && num[0] != '8'){
    cout << "otros\n";
    return;
  }

  if (num[1] != '0' && num[1] != '9'){
    cout << "fijo\n";
    return;
  }

  if (num[1] != '0'){
    cout << "otros\n";
    return;
  }

  if (num[0] == '8'){
    if (num[2] == '3' || num[2] == '6' || num[2] == '7'){
      cout << "$$$\n";
      return;
    }
  } else {
    if (num[2] == '5' || num[2] == '7'){
      cout << "$$$\n";
      return;
    }
  }

  cout << "otros\n";
}

int main(){
  int T; cin >> T;
  while(T--) solve();
  return 0;
}