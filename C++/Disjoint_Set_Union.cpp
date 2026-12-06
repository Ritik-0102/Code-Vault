#include<iostream>
#include<vector>

using namespace std;

class DisjointSetUnion{
    int n;
    vector<int> parent;
    vector<int> rank;

    public:
    DisjointSetUnion(int n){
        this->n = n;
        parent.resize(n);
        rank.resize(n);
        for(int i = 0; i < n; i++){
            parent[i] = i;
            rank[i] = 0;
        }
    }

    void unionByRank(int a, int b){
        int parentA = findParent(a);
        int parentB = findParent(b);

        if(parentA == parentB){
            return;
        }

        if(rank[parentA] < rank[parentB]){
            parent[parentA] = parentB;
        }
        else if(rank[parentA] > rank[parentB]){
            parent[parentB] = parentA;
        }
        else{
            parent[parentB] = parentA;
            rank[parentA]++;
        }
    }

    int findParent(int x){
        if(parent[x] == x){
            return x;
        }
        return parent[x] = findParent(parent[x]);
    }
};

int main(){
    DisjointSetUnion dsu(5);

    dsu.unionByRank(0, 1);
    dsu.unionByRank(1, 2);
    dsu.unionByRank(3, 4);

    cout << "Parent of 0: " << dsu.findParent(0) << endl;
    cout << "Parent of 1: " << dsu.findParent(1) << endl;
    cout << "Parent of 2: " << dsu.findParent(2) << endl;
    cout << "Parent of 3: " << dsu.findParent(3) << endl;
    cout << "Parent of 4: " << dsu.findParent(4) << endl;

    return 0;
}