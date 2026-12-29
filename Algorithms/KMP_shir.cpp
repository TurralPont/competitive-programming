#include <iostream>
#include <vector>
#include <string>

using namespace std;

int piFunc(string palabra, int pos){
  if (pos == 0) return 0;
  if (palabra[piFunc(palabra, pos-1)]==palabra[pos]){
    return piFunc(palabra, pos-1)+1;
  } else
  {
    return 0;
  }
  
}
//bacbababaabcbab
int main(){
  string texto = "uytreababacarew";
  string palabra = "ababaca";
  vector<int> failList;
  for (int i = 0; palabra.size() > failList.size();i++){
    failList.push_back(piFunc(palabra,i));
  }
  int txt = texto.size(), pb = palabra.size();
  for (int i = 0; i<=txt-pb;i++){
    for (int j = 0; j<pb;j++){
      if (palabra[j]!=texto[i+j]) break;
      if (j==pb-1){
        cout << "Desde " << i << " hasta " << j+i << endl;
      }
    }
  }
  return 0;
}