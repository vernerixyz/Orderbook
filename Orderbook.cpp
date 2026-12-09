#include "Orderbook.hh"

#include <iostream>

void Orderbook::addOrder(Order order) {
    if (order.getQuantity() == 0 || order.getId() <= 0) {
        std::cout << "Order rejected: quantity and ID must be positive.\n";
        return;
    }
    if (order.getType() == OrderType::Limit && order.getPrice() == 0) {
        std::cout << "Order rejected: limit price must be positive.\n";
        return;
    }
    if (order.getSide() != Side::Buy && order.getSide() != Side::Sell) {
        std::cout << "Order rejected: invalid side.\n";
        return;
    }
    if (getOrderQuantity(order.getId()) != 0) {
        std::cout << "Order rejected: ID is already in use.\n";
        return;
    }

    if (order.getSide() == Side::Buy) {
        while (order.getQuantity() > 0 && !asks.empty()) {
            auto bestAsk = asks.begin();

            if (order.getType() == OrderType::Limit && order.getPrice() < bestAsk->first) {
                break;
            }

            Order& restingOrder = bestAsk->second.front();
            matchOrders(order, restingOrder);

            if (restingOrder.getQuantity() == 0) {
                bestAsk->second.pop_front();
            }
            if (bestAsk->second.empty()) {
                asks.erase(bestAsk);
            }
        }

        if (order.getType() == OrderType::Limit && order.getQuantity() > 0) {
            bids[order.getPrice()].push_back(order);
        }
    } else {
        while (order.getQuantity() > 0 && !bids.empty()) {
            auto bestBid = bids.begin();
            if (order.getType() == OrderType::Limit && order.getPrice() > bestBid->first) {
                break;
            }

            Order& restingOrder = bestBid->second.front();
            matchOrders(order, restingOrder);

            if (restingOrder.getQuantity() == 0) {
                bestBid->second.pop_front();
            }
            if (bestBid->second.empty()) {
                bids.erase(bestBid);
            }
        }

        if (order.getType() == OrderType::Limit && order.getQuantity() > 0) {
            asks[order.getPrice()].push_back(order);
        }
    }

    if (order.getType() == OrderType::Market && order.getQuantity() > 0) {
        std::cout << "Market order " << order.getId()
                  << ": canceled unfilled quantity " << order.getQuantity() << ".\n";
    }
}

bool Orderbook::cancelOrder(int id) {
    for (auto level = bids.begin(); level != bids.end(); ++level) {
        auto& orders = level->second;
        for (auto order = orders.begin(); order != orders.end(); ++order) {
            if (order->getId() == id) {
                orders.erase(order);
                if (orders.empty()) {
                    bids.erase(level);
                }
                return true;
            }
        }
    }
    for (auto level = asks.begin(); level != asks.end(); ++level) {
        auto& orders = level->second;
        for (auto order = orders.begin(); order != orders.end(); ++order) {
            if (order->getId() == id) {
                orders.erase(order);
                if (orders.empty()) {
                    asks.erase(level);
                }
                return true;
            }
        }
    }
    return false;
}

bool Orderbook::modifyOrder(int id, PRICE newPrice, QUANTITY newQuantity) {
    if (newPrice == 0 || newQuantity == 0) {
        return false;
    }

    Order* order = findRestingOrder(id);
    if (order == nullptr) {
        return false;
    }
    if (newPrice == order->getPrice() && newQuantity <= order->getQuantity()) {
        order->setQuantity(newQuantity);
        return true;
    }

    Order replacement{newPrice, id, newQuantity, order->getSide()};
    cancelOrder(id);
    addOrder(replacement);
    return true;
}

Order* Orderbook::findRestingOrder(int id) {
    for (auto& priceLevel : bids) {
        for (auto& order : priceLevel.second) {
            if (order.getId() == id) {
                return &order;
            }
        }
    }
    for (auto& priceLevel : asks) {
        for (auto& order : priceLevel.second) {
            if (order.getId() == id) {
                return &order;
            }
        }
    }
    return nullptr;
}

void Orderbook::matchOrders(Order& incomingOrder, Order& restingOrder) {
    QUANTITY tradedQuantity = incomingOrder.getQuantity();
    if (restingOrder.getQuantity() < tradedQuantity) {
        tradedQuantity = restingOrder.getQuantity();
    }

    incomingOrder.setQuantity(incomingOrder.getQuantity() - tradedQuantity);
    restingOrder.setQuantity(restingOrder.getQuantity() - tradedQuantity);

    std::cout << "Trade: order " << incomingOrder.getId()
              << " matched order " << restingOrder.getId()
              << ", quantity " << tradedQuantity << ", price ";
    printPrice(restingOrder.getPrice());
    std::cout << '\n';
}

QUANTITY Orderbook::getOrderQuantity(int id) const {
    for (const auto& priceLevel : bids) {
        for (const auto& order : priceLevel.second) {
            if (order.getId() == id) {
                return order.getQuantity();
            }
        }
    }
    for (const auto& priceLevel : asks) {
        for (const auto& order : priceLevel.second) {
            if (order.getId() == id) {
                return order.getQuantity();
            }
        }
    }
    return 0;
}

void Orderbook::printPrice(PRICE price) const {
    std::cout << price / 100 << '.';
    if (price % 100 < 10) {
        std::cout << '0';
    }
    std::cout << price % 100;
}

void Orderbook::printOrderbook() const {
    std::cout << "BIDS\n";
    if (bids.empty()) {
        std::cout << "(empty)\n";
    }
    for (const auto& priceLevel : bids) {
        printPrice(priceLevel.first);
        std::cout << '\n';
        for (const auto& order : priceLevel.second) {
            std::cout << "  id: " << order.getId()
                      << " qt: " << order.getQuantity() << '\n';
        }
    }

    std::cout << "ASKS\n";
    if (asks.empty()) {
        std::cout << "(empty)\n";
    }
    for (const auto& priceLevel : asks) {
        printPrice(priceLevel.first);
        std::cout << '\n';
        for (const auto& order : priceLevel.second) {
            std::cout << "  id: " << order.getId()
                      << " qt: " << order.getQuantity() << '\n';
        }
    }
}
