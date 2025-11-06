#include <iostream>
#include <algorithm>
using namespace std;

int main(){
    int n;
    cin>>n;
    int a[n][n];
    int b[55]={};
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            cin>>a[i][j];
            int id=min(min(i,n-1-i),min(j,n-1-j));
            b[id]+=a[i][j];
        }
    }
    int ans=0;
    for(int i=0;i<55;i++){
        ans=max(ans,b[i]);
    }
    cout<<ans<<'\n';
    return 0;
}