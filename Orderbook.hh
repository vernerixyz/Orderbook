#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include "Order.hh"
#include <map>
#include <list>

class Orderbook {
public:
    void addOrder(Order order);
    bool cancelOrder(int id);
    bool modifyOrder(int id, PRICE newPrice, QUANTITY newQuantity);

    void printOrderbook() const;
    
    QUANTITY getOrderQuantity(int id) const;

private:
    Order* findRestingOrder(int id);
    void matchOrders(Order& incomingOrder, Order& restingOrder);
    void printPrice(PRICE price) const;

    // bids is buy side, asks is sell side 
    std::map<PRICE, std::list<Order>, std::greater<PRICE>> bids;
    std::map<PRICE, std::list<Order>, std::less<PRICE>> asks;
};

#endif // ORDERBOOK_H
