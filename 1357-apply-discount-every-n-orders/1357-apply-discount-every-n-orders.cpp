class Cashier {
public:
    map<int,int> mp;
    int dis;
    int N;
    int cnt;
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        for(int i = 0; i < products.size(); i++){
            mp[products[i]] = prices[i];
        }
        dis = discount;
        N = n;
        cnt = 0;
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        double bill = 0;
        for(int i = 0; i < product.size(); i++){
            bill += mp[product[i]] * amount[i];
        }
        cnt++;
        if(cnt % N == 0){
            bill = bill * (100.0 - (double)dis) / 100.0;
        }
        return bill;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */