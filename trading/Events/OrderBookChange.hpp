#pragma once
#include "Event.hpp"

class OrderBookChange: virtual public Event {
private:
    Ticker ticker;
    Side side;
    float quantity;
    float price;
public:

    OrderBookChange(Ticker &ticker_, Side &side_, float &quantity_, float &price_): ticker(ticker_), side(side_), quantity(quantity_), price(price_) {} 


    void triggerStrategies(std::vector<std::unique_ptr<Strategy>> &strategies) override {
        for(auto &strategy: strategies) {
            strategy->on_orderbook_update(ticker, side, quantity, price);
        }
    }
};