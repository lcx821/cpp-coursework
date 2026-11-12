// 编写购物车结算程序.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
using namespace std;

class Product {
public:
    Product(string, double, double);
    void printInfo();
    double getTotalPrice();
private:
    string name;
    double price;
    double quantity;
};

Product::Product(string aname, double aprice, double aquantity)
    :name(aname), price(aprice), quantity(aquantity) {
}
void Product::printInfo() {
    cout << name << "，" << price << "，" << quantity << endl;
}
double Product::getTotalPrice() {
    return price * quantity;
}
class ShoppingCart {
public:
    ShoppingCart();
    void addProduct(Product* product);
    double checkout();
    void printInvoice();
private:
    Product* products[20];
    int itemCount;
};
ShoppingCart::ShoppingCart() {
    itemCount = 0;
    for (int i = 0; i < 20; i++) {
        products[i] = nullptr;
    }
}
void ShoppingCart::addProduct(Product* product) {
    if (itemCount < 20) {
        products[itemCount] = product;
        itemCount++;
    }
    else {
        cout << "购物车已满！" << endl;
    }
}
double ShoppingCart::checkout() {
    double total = 0.0;
    for (int i = 0; i < itemCount; i++) {
        total += products[i]->getTotalPrice();
    }
    return total;
}
void ShoppingCart::printInvoice() {
    for (int i = 0; i < itemCount; i++) {
        products[i]->printInfo();
    }
}

int main() {
    ShoppingCart myCart;
    Product tShirt("T shirt", 79, 2);// 创建服装对象，名称、价格、数量 
    Product suit("suit", 1099, 1);  // 套装 
    Product hat("hat", 129, 3);  // 帽子 
    Product tv("tv set", 4899, 1); // 创建家电对象，名称、价格、数量 
    Product ac("air condition", 5280, 1);// 空调 
    // 将商品添加到购物车 
    myCart.addProduct(&tShirt);
    myCart.addProduct(&suit);
    myCart.addProduct(&hat);
    myCart.addProduct(&tv);
    myCart.addProduct(&ac);
    myCart.checkout();   // 购物车商品结算，显示顾客需要支付的总金额 
    cout << "您需要支付: " << myCart.checkout() << " 元" << endl;
    myCart.printInvoice(); // 将购物清单输出到显示器上 
    return 0;
}
// 运行程序: Ctrl + F5 或调试 >“开始执行(不调试)”菜单
// 调试程序: F5 或调试 >“开始调试”菜单

// 入门使用技巧: 
//   1. 使用解决方案资源管理器窗口添加/管理文件
//   2. 使用团队资源管理器窗口连接到源代码管理
//   3. 使用输出窗口查看生成输出和其他消息
//   4. 使用错误列表窗口查看错误
//   5. 转到“项目”>“添加新项”以创建新的代码文件，或转到“项目”>“添加现有项”以将现有代码文件添加到项目
//   6. 将来，若要再次打开此项目，请转到“文件”>“打开”>“项目”并选择 .sln 文件
