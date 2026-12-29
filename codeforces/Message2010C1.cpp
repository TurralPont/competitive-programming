#include <iostream>
#include <string>

using namespace std;

int main(){
  string word; cin >> word;

  int pos = word.size() / 2 - (word.size() % 2 == 0);
  while(pos > 0){
    bool apto = true;
    for (int j=0; j<pos; ++j){
      if (word[j] != word[j+pos]){
        apto = false;
        break;
      }
    }
    if (apto) {
      int tam = (word.size() - pos) - pos;
      for (int i=0; i<tam; ++i){
        if (word[pos+i] != word[word.size()-tam+i]) apto = false;
      }

      if (apto) break;
    }
    pos--;
  }

  if (pos == 0) {
    cout << "NO\n";
    return 0;
  }

  cout << "YES\n";
  for (int i=pos; i<word.size(); ++i){
    cout << word[i];
  }
  cout << '\n';
  return 0;
} 