#pragma once
#include <cstdint>
#include <string>
#include <iostream>

enum class Side { buy = 0, sell = 1 };
enum class Ticker : std::uint8_t { TEAM_A = 0 }; // NOLINT

/**
 * Place a market order
 *
 * @param side Side of the order to place ("BUY" or Side::sell)
 * @param ticker Ticker of the order to place ("TEAM_A")
 * @param quantity Volume of the order to place
 *
 * @return (ignore return value)
 */
bool place_market_order(Side side, Ticker ticker, float quantity);

/**
 * Place a limit order
 *
 * @param side Side of the order to place ("BUY" or Side::sell)
 * @param ticker Ticker of the order to place (Ticker::TEAM_A)
 * @param quantity Volume of the order to place
 * @param price Price of the order to place - MUST be between 0.0 and 100.0 (percentage)
 * @param ioc Immediate or cancel
 *
 * @return order_id
 */
std::int64_t place_limit_order(Side side, Ticker ticker, float quantity,
                               float price, bool ioc = false);

/**
 * Cancel an order
 *
 * @param ticker Ticker the original order was placed on
 * @param order_id Order_id returned by place_limit_order
 *
 * @return (ignore return value)
 */

bool cancel_order(Ticker ticker, std::int64_t order_id);

// Prints log, viewable in the sandbox after 5mins. Might help for debugging
// DO NOT USE std::cout. Your code will not work
void println(const std::string &text) {
  std::cout << text << '\n';
};