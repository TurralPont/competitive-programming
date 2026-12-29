#include <iostream>
#include <string>

using namespace std;

int main(){
  string original; cin >> original;
  int Q; cin >> Q;

  int best = -1; string bestStr;
  while (Q--){
    string actual; cin >> actual;
    int actualEquals=0;
    for (int i=0; i<original.size(); ++i){
      if (actual[i] == original[i]) actualEquals++;
    }

    if (actualEquals > best){
      bestStr = actual;
      best = actualEquals;
    }
  }

  cout << bestStr << '\n';
  return 0;
}