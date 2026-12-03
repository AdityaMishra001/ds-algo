class Solution {
public:
    vector<int>topoSort(vector<int>&indeg,unordered_map<int,unordered_set<int>>&adj,int n){
        queue<int>q;
        for(int i=0;i<n;i++){
            if(!indeg[i])q.push(i);
        }
        vector<int>order;
        while(!q.empty()){
            auto curr=q.front();
            q.pop();
            order.push_back(curr);
            for(auto &neigh:adj[curr]){
                if(!--indeg[neigh])
                    q.push(neigh);
            }
        }

        return order;
    }
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        unordered_map<int,unordered_set<int>> itAdj, grpAdj;
        vector<int> itIndeg(n, 0), grpIndeg(m, 0);
        for (int v = 0; v < beforeItems.size(); v++) {
            for (int& u : beforeItems[v]) {
                itAdj[u].insert(v);
                itIndeg[v]++;

                int gu = group[u];
                int gv = group[v];
                if (gu != gv && grpAdj[gu].insert(gv).second)
                    grpAdj[gu].insert(gv), grpIndeg[gv]++;
            }
        }

        vector<int>grpOrder=topoSort(grpIndeg,grpAdj,m);
        if(grpOrder.size()<m)
            return {};

        vector<int>itOrder=topoSort(itIndeg,itAdj,n);
        if(itOrder.size()<n)
            return {};
        
        vector<vector<int>>buckets(m);
        for(int &item:itOrder){
            buckets[group[item]].push_back(item);
        }

        vector<int>ans;
        for(int &g:grpOrder){
            ans.insert(ans.end(),buckets[g].begin(),buckets[g].end());
        }
        return ans;
    }
};