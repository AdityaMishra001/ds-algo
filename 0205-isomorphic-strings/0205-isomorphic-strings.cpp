class Solution {
public:
    bool isIsomorphic(string s, string t) {
        int n=s.size();
        vector<bool>visited(256,false);
        vector<int>map(256,0);

        for(int i=0;i<n;i++){
            if(map[s[i]]==0 && visited[t[i]]==false){
                map[s[i]]=t[i];
                visited[t[i]]=true;
            }
            else if(map[s[i]]==t[i])
            continue;
            else if(map[s[i]]!=t[i] || visited[t[i]])
                    return 0;
            
        }

        // for(int i=0;i<n;i++){
        //     if(map[s[i]]!=t[i])
        //         return 0; 
        // }
        return 1;
    }
};