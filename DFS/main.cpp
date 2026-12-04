#include <bits/stdc++.h>
using namespace std;
using vv = vector<vector<casilla>>;

typedef struct casilla{
  int lados[4];
  bool visit = false;
}

void dfs(int node, vv& lab, int lnode){
  lab[node]->visit = true;

  for(auto& x : lab[node]){
    if(lab[x]->visit == true && x != lnode) // nodo examinado NO es padre, aplicar recusivsmen dfs y otras cosas
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  vv lab;
  
  return 0;
}
