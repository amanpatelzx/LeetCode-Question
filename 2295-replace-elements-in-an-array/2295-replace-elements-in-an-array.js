/**
 * @param {number[]} nums
 * @param {number[][]} operations
 * @return {number[]}
 */
var arrayChange = function(nums, operations) {
    let n = nums.length;
    const mp = new Map();
    for(let i = 0; i < n; i++){
        if(!mp.has(nums[i])){
            mp.set(nums[i], []);
        }
        mp.get(nums[i]).push(i);
    }
    let m = operations.length;
    for(let i = 0; i < m; i++){
        let a = operations[i][0];
        let b = operations[i][1];
        if(!mp.has(b)){
            mp.set(b, mp.get(a));
            mp.delete(a);
        }
    }
    for(let [val, arr] of mp){
        for(let idx of arr){
            nums[idx] = val;
        }
    }
    return nums;
};