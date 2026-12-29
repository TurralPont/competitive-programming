#include <iostream>
#include <vector>
#include <string>

using namespace std; // bad

int main(){
  string str; cin >> str;
  int N = str.size();

  vector<int> piFunc(N); piFunc[0] = 0;
  int c = 0;
  for (int i = 1; i < (int)str.size(); i++) {
    while (c != 0 && str[c] != str[i]) c = piFunc[c - 1];

    if (str[c] == str[i]) c++;
    piFunc[i] = c;
  }

  for (int n : piFunc) cout << n << ' ';
  cout << '\n';

  return 0;
}