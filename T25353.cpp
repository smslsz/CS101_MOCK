#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <map>
using namespace std;

int lowbit(int x){
    return x&(-x);
}
class BIT {
private:
    vector<int> depth;
    int length;
public:
    BIT(int len) : length(len){
        depth.resize(len,-1);
    }
    void update(int id,int newvalue){
        while(id<=length){
            depth[id-1]=max(depth[id-1],newvalue);
            id+=lowbit(id);
        }
    }
    int findmax(int id){
        int f=-1;
        while(id>0){
            f=max(f,depth[id-1]);
            id-=lowbit(id);
        }
        return f;
    }
};
int main(){
    int n,d;
    cin>>n>>d;
    vector<int> heights(n,0);
    for(int i=0;i<n;i++){
        cin>>heights[i];
    }
    vector<int> sortheights=heights;
    sort(sortheights.begin(),sortheights.end());
    sortheights.erase(unique(sortheights.begin(),sortheights.end()),sortheights.end());
    int t=sortheights.size();
    unordered_map<int,int> mp;
    for(int i=0;i<t;i++){
        mp[sortheights[i]]=i;
    }
    BIT stree(t);
    BIT rtree(t);
    map<int,vector<int>> depclass;
    for(int height : heights){
        int sortid=upper_bound(sortheights.begin(),sortheights.end(),height-d-1)-sortheights.begin();
        int rsortid=t-(lower_bound(sortheights.begin(),sortheights.end(),height+d+1)-sortheights.begin());
        int max1=stree.findmax(sortid);
        int max2=rtree.findmax(rsortid);
        int de=max(max1,max2)+1;

        stree.update(mp[height]+1,de);
        rtree.update(t-mp[height],de);
        depclass[de].push_back(height);
    }
    for(auto &p:depclass){
        sort(p.second.begin(),p.second.end());
        for(int height : p.second){
            cout<<height<<'\n';
        }
    }
    return 0;
}