class Solution {
public:
    int find(vector<int> &arr, int l, int r, long long t) {
		int id = r + 1;
		while (l <= r) {
			int m = l + (r - l)/2;
			if (arr[m]>t) {
				id = m;
				r = m - 1;
			} else {
				l = m + 1;
			}
		}
		return id;
	}
	int merge(vector<int> &arr, int l, int m, int r) {
		int i = l, j = m + 1, ct = 0;
        while(i<=m){
            while(j<=r && 1LL*arr[i]>2LL*arr[j])
                j++;
            ct+=j-(m+1);

            i++;
        }
        vector<int>temp;
        temp.reserve(r-l+1);
        i=l,j=m+1;
		while (i <= m && j <= r) {
			if (arr[i] <= arr[j]) {
				temp.push_back(arr[i++]);
			} else {
				temp.push_back(arr[j++]);
			}
		}
		while (i <= m) {
			temp.push_back(arr[i++]);
		}
		while (j <= r) {
			temp.push_back(arr[j++]);
		}
		
		for (int k = 0; k <temp.size(); k++) {
			arr[k+l] = temp[k];
		}
		return ct;
	}
	int revPairs(vector<int> &arr, int l, int r) {
		if (l >= r)return 0;
		int m = l + (r - l)/2;
		return revPairs(arr, l, m)
		+revPairs(arr, m + 1, r)
		+merge(arr, l, m, r);
	}
    int reversePairs(vector<int>& arr) {
        return revPairs(arr, 0, arr.size() - 1);
    }
};