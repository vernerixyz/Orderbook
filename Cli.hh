#ifndef CLI_H
#define CLI_H

#include "Orderbook.hh"
#include <string>

class Cli {
public:
    void run();

private:
    bool parseUnsigned(const std::string& text, unsigned int& value) const;
    bool parsePrice(const std::string& text, PRICE& price) const;
    std::string lowercase(std::string text) const;
    void printHelp() const;

    Orderbook orderbook;
    // Unsigned leaves room to detect exhaustion after the final positive int ID.
    unsigned int nextId = 1;
};

#endif // CLI_H
