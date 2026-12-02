class Solution {
        vector<int>parent,size;
        int n;
        int find(int x){
            if(x==parent[x])return x;
            return parent[x]=find(parent[x]);
        }
        void merge(int x,int y){
            x=find(x),y=find(y);
            if(x==y)return;
            if(size[x]<size[y])swap(x,y);
            parent[y]=x;
            size[x]+=size[y];
        }
    
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        // setting up dsu
        n=s.size();
        size.assign(n,1);
        parent.reserve(n);
        for(int i=0;i<n;i++){
            parent.push_back(i);
        }
        // generating dsu
        for(const auto&p:pairs){
            merge(p[0],p[1]);
        }
        // filling alphabets,
        // component wise
        unordered_map<int,vector<int>>component;
        for(int i=0;i<n;++i){
            int root=find(i);
            if(!component.count(root))
                component[root].assign(26,0);

            component[root][s[i]-'a']++;
        }

        for(int i=0;i<n;i++){
            int root=find(i);
            vector<int>&freq=component[root];
            for(int j=0;j<26;j++){
                if(freq[j]){
                    s[i]=j+'a';
                    freq[j]--;
                    break;
                }
            }
        }
        return s;
    }
};