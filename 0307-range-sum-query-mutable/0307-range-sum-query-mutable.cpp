class NumArray {
public:
    vector<int> seg;
    int n;
    void buildSeg(vector<int> &nums, int node, int low, int high){
        if(low == high){
            seg[node] = nums[low];
            return;
        }
        int mid = low + (high - low) / 2;
        buildSeg(nums, 2*node+1, low , mid);
        buildSeg(nums, 2*node+2, mid+1 , high);

        seg[node] = seg[2*node + 1] + seg[2*node + 2];
    }
    NumArray(vector<int>& nums) {
        n = nums.size();
        seg.resize(4*n+2);
        buildSeg(nums, 0, 0, n-1);
    }
    void updateVal(int node, int low, int high, int idx, int val){
        if(low == high){
            seg[node] = val;
            return;
        }
        int mid = low + (high - low) / 2;
        if(idx > mid) updateVal(2*node +2, mid+1, high, idx, val);
        else updateVal(2*node +1, low, mid, idx, val);

        seg[node] = seg[2*node+1] + seg[2*node+2];
    }
    void update(int index, int val) {
        updateVal(0, 0, n-1, index, val);
    }
    
    int getSum(int node, int low, int high , int left, int right){
        if(low > right || high < left) return 0;
        if(low >= left && high <= right) return seg[node];

        int mid = low + (high - low) / 2;
        return getSum(2*node+1, low, mid, left, right) + getSum(2*node+2, mid+1, high, left, right);
    }
    int sumRange(int left, int right) {
        return getSum(0, 0, n-1, left, right);
    }
};

/**
 * Your NumArray object will be instantiated and called as such:
 * NumArray* obj = new NumArray(nums);
 * obj->update(index,val);
 * int param_2 = obj->sumRange(left,right);
 */