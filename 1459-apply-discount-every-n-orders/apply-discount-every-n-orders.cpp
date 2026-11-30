class Cashier {
public:
    int n,discount;
    int customerCount;
    unordered_map<int,int> mp;
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n=n;
        this->discount=discount;
        customerCount=0;

        //store producr ID and price
        for(int i=0;i<products.size();i++)
            mp[products[i]]=prices[i];
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        double total=0;

        //cal original bill
        for(int i=0;i<product.size();i++)
            total+=mp[product[i]]*amount[i];

        customerCount++;

        if(customerCount%n==0)
            total=total*(100-discount)/100.0;
        
        return total;
    }

};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */