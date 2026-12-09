#include <iostream>
#include <string>
#include <sstream>
#include <limits>
#include <cctype>
#include "Cli.hh"

// Read digits only. Check the range before each multiplication and addition.
bool Cli::parseUnsigned(const std::string& text, unsigned int& value) const {
    if (text.empty()) {
        return false;
    }
    unsigned int result = 0;
    for (char character : text) {
        if (character < '0' || character > '9') {
            return false;
        }
        unsigned int digit = static_cast<unsigned int>(character - '0');
        if (result > (std::numeric_limits<unsigned int>::max() - digit) / 10) {
            return false;
        }
        result = result * 10 + digit;
    }
    value = result;
    return true;
}

// Convert dollars and up to two decimal digits directly into integer cents.
bool Cli::parsePrice(const std::string& text, PRICE& price) const {
    auto decimalPoint = text.find('.');
    PRICE dollars = 0;
    if (!parseUnsigned(text.substr(0, decimalPoint), dollars)) {
        return false;
    }

    PRICE cents = 0;
    if (decimalPoint != std::string::npos) {
        std::string fraction = text.substr(decimalPoint + 1);
        if (fraction.empty() || fraction.size() > 2 || !parseUnsigned(fraction, cents)) {
            return false;
        }
        if (fraction.size() == 1) {
            cents *= 10;
        }
    }

    if (dollars > (std::numeric_limits<PRICE>::max() - cents) / 100) {
        return false;
    }
    price = dollars * 100 + cents;
    return price > 0;
}

std::string Cli::lowercase(std::string text) const {
    for (char& character : text) {
        character = static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
    }
    return text;
}

void Cli::printHelp() const {
    std::cout << "Commands:\n"
              << "  Limit <Buy/Sell> <price> <quantity>\n"
              << "  Market <Buy/Sell> <quantity>\n"
              << "  Cancel <id>\n"
              << "  Modify <id> <price> <remaining-quantity>\n"
              << "  Book (prints the Order Book)\n"
              << "  Help\n"
              << "  Quit\n"
              << "Prices accept 0, 1, or 2 decimals.\n";
}

void Cli::run() {
    const unsigned int maxId = static_cast<unsigned int>(std::numeric_limits<int>::max());
    std::cout << "Limit Order Book\n";
    printHelp();

    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) {
            break;
        }
        std::istringstream input(line);
        std::string command;
        input >> command;
        command = lowercase(command);
        if (command.empty()) {
            continue;
        }

        std::string extra;
        if (command == "help" || command == "book" || command == "quit") {
            if (input >> extra) {
                std::cout << "Error: this command takes no arguments.\n";
                continue;
            }
            if (command == "quit") {
                break;
            }
            if (command == "help") {
                printHelp();
            } else {
                orderbook.printOrderbook();
            }
            continue;
        }

        if (command == "limit" || command == "market") {
            std::string sideText, priceText, quantityText;
            if (command == "limit") {
                input >> sideText >> priceText >> quantityText;
            } else {
                input >> sideText >> quantityText;
            }
            if (!input || (input >> extra)) {
                std::cout << "Error: check the command format. Type Help for examples.\n";
                continue;
            }

            Side side;
            sideText = lowercase(sideText);
            if (sideText == "buy") {
                side = Side::Buy;
            } else if (sideText == "sell") {
                side = Side::Sell;
            } else {
                std::cout << "Error: side must be Buy or Sell.\n";
                continue;
            }

            PRICE price = 0;
            if (command == "limit" && !parsePrice(priceText, price)) {
                std::cout << "Error: price must be positive, within range, and have at most 2 decimal places.\n";
                continue;
            }
            QUANTITY quantity = 0;
            if (!parseUnsigned(quantityText, quantity) || quantity == 0) {
                std::cout << "Error: quantity must be a positive whole number within range.\n";
                continue;
            }
            if (nextId > maxId) {
                std::cout << "Error: all order IDs for this session have been used.\n";
                continue;
            }

            int id = static_cast<int>(nextId);
            std::cout << "Order ID: " << id << '\n';
            if (command == "limit") {
                orderbook.addOrder(Order{price, id, quantity, side});
            } else {
                orderbook.addOrder(Order{id, quantity, side});
            }
            ++nextId;
            continue;
        }

        if (command == "cancel" || command == "modify") {
            std::string idText, priceText, quantityText;
            input >> idText;
            if (command == "modify") {
                input >> priceText >> quantityText;
            }
            if (!input || (input >> extra)) {
                std::cout << "Error: check the command format. Type Help for examples.\n";
                continue;
            }

            unsigned int parsedId = 0;
            if (!parseUnsigned(idText, parsedId) || parsedId == 0 || parsedId > maxId) {
                std::cout << "Error: ID must be a positive whole number within range.\n";
                continue;
            }
            int id = static_cast<int>(parsedId);
            if (command == "cancel") {
                if (orderbook.cancelOrder(id)) {
                    std::cout << "Order " << id << " canceled.\n";
                } else {
                    std::cout << "Order " << id << " is not active.\n";
                }
            } else {
                PRICE price = 0;
                QUANTITY quantity = 0;
                if (!parsePrice(priceText, price) || !parseUnsigned(quantityText, quantity) || quantity == 0) {
                    std::cout << "Error: use a valid positive price and whole-number quantity.\n";
                    continue;
                }
                if (orderbook.modifyOrder(id, price, quantity)) {
                    std::cout << "Order " << id << " modified.\n";
                } else {
                    std::cout << "Order " << id << " is not active.\n";
                }
            }
            continue;
        }
        std::cout << "Error: unknown command. Type Help for examples.\n";
    }
}
