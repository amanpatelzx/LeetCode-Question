function threeSum(nums: number[]): number[][] {
    let n : number = nums.length;
    nums.sort((a,b) => a-b);
    
    let mp = new Map<number, number>();
    let set = new Set<string>();
    let v : number[] = [];
    for(let i = 0; i < n; i++){
        if(!mp.has(nums[i])){
            mp.set(nums[i], 1);
            v.push(nums[i]);
        }
        else{
            if(mp.get(nums[i]) <= 3){
                v.push(nums[i]);
            }
            mp.set(nums[i], mp.get(nums[i]) + 1);
        }
    }
    let res : number[][] = [];
    n = v.length;
    nums = v;
    for(let i = 0; i < n; i++){
        for(let j = i+1; j < n; j++){
            let req = -1 * (nums[i] + nums[j]);
            if(mp.has(req)){
                let cnt = mp.get(req);
                if(nums[i] == req) cnt--;
                if(nums[j] == req) cnt--;
                if(cnt > 0){
                    let arr = [nums[i], nums[j], req];
                    arr.sort((a,b) => a-b);
                    let key = arr.join(','); 
                    if(!set.has(key)){
                        res.push(arr);
                        set.add(key);
                    }
                    //set.add(key);
                }
            }
        }
    }
    return res;
};