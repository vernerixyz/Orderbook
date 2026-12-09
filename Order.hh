#ifndef ORDER_H
#define ORDER_H

enum class Side {
    Buy,
    Sell
};

enum class OrderType {
    Limit,
    Market
};

// Price is computed as non negative integer eg. 10012 means 100.12 usd or eur
using PRICE = unsigned int;
using QUANTITY = unsigned int;

class Order {
public:
    Order(PRICE price, int id, QUANTITY quantity, Side side);
    Order(int id, QUANTITY quantity, Side side);

    PRICE getPrice() const;
    int getId() const;
    QUANTITY getQuantity() const;
    Side getSide() const;
    OrderType getType() const;

    void setQuantity(QUANTITY quantity);

private:
    PRICE price;
    int id;
    QUANTITY quantity;
    Side side;
    OrderType type;
};

#endif // ORDER_H
