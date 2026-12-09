#include "Order.hh"

Order::Order(PRICE price_, int id_, QUANTITY quantity_, Side side_)
    : price(price_), id(id_), quantity(quantity_), side(side_), type(OrderType::Limit) {
}

Order::Order(int id_, QUANTITY quantity_, Side side_)
    : price(0), id(id_), quantity(quantity_), side(side_), type(OrderType::Market) {
}

PRICE Order::getPrice() const {
    return price;
}

int Order::getId() const {
    return id;
}

QUANTITY Order::getQuantity() const {
    return quantity;
}

Side Order::getSide() const {
    return side;
}

OrderType Order::getType() const {
    return type;
}

void Order::setQuantity(QUANTITY quantity_) {
    quantity = quantity_;
}
