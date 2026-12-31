#include <iostream>
#include <map>
#include <string>
#include <algorithm>

using namespace std;

void solve(){
  map<string, string> word;

  string str; cin >> str;
  while(str != "."){
    string aux = str;
    if (aux.size() > 3) sort(aux.begin()+1, aux.end()-1);

    if (word.count(aux)){
      word[aux] = "-"; 
    } else {
      word[aux] = str;
    }

    cin >> str;
  }

  cin >> str;
  while(str != "."){
    string aux = str;
    if (aux.size() > 3) sort(aux.begin()+1, aux.end()-1);

    if (word.count(aux) && word[aux] != "-"){
      cout << word[aux] << ' ';
    } else {
      cout << str << ' ';
    }

    cin >> str;
  }
  cout << ".\n";
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}