class Cashier {
public:
    int n, discount, count;
    int priceOf[201];

    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        count = 0;
        for (int i = 0; i < (int)products.size(); i++) priceOf[products[i]] = prices[i];
    }

    double getBill(vector<int> product, vector<int> amount) {
        count++;
        long long bill = 0;
        for (int i = 0; i < (int)product.size(); i++) {
            bill += (long long)priceOf[product[i]] * amount[i];
        }
        if (count % n == 0) {
            return bill * (100 - discount) / 100.0;
        }
        return (double)bill;
    }
};