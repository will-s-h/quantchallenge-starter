#include <iostream>
#include <ctime>
#include <fstream>
#include <queue>
#include <string>
#include <sstream>
#include <memory>
#include "Events/Event.hpp"
#include "Events/GameChange.hpp"
#include "Events/OrderBookChange.hpp"
#include "Events/TradeChange.hpp"
#include "StrategiesOrchestrator.hpp"
#include "Strategies/Strategy.hpp"

std::istream& operator>>( std::istream& is, Ticker& i )
{
    int tmp ;
    if ( is >> tmp )
        i = static_cast<Ticker>( tmp ) ;
    return is ;
}

std::istream& operator>>( std::istream& is, Side& i )
{
    int tmp ;
    if ( is >> tmp )
        i = static_cast<Side>( tmp ) ;
    return is ;
}

static std::unique_ptr<Event> parseEvent(std::string &event) {
    std::stringstream ss(event);
    std::string type;
    ss >> type;
    if(type == "on_trade") {
        Ticker ticker;
        Side side;
        float quantity;
        float price;
        ss >> ticker >> side >> quantity >> price;
        return std::make_unique<TradeChange>(ticker, side, quantity, price);
    }
    else if(type == "on_order_book") {
        Ticker ticker;
        Side side;
        float quantity;
        float price;
        ss >> ticker >> side >> quantity >> price;
        return std::make_unique<OrderBookChange>(ticker, side, quantity, price);
    }
    else  {
        std::string event_type;
        std::string home_away;
        int home_score;
        int away_score;
        std::string player_name;
        std::string substituted_player_name;
        std::string shot_type;
        std::string assist_player;
        std::string rebound_type;
        std::string coordinate_x;
        std::string coordinate_y;
        std::string time_seconds;
        ss >> event_type >> home_away >> home_score >> away_score >> player_name >> substituted_player_name >> shot_type >> assist_player >> rebound_type >> coordinate_x >> coordinate_y >> time_seconds;
        return std::make_unique<GameChange>(event_type, home_away, home_score, away_score, 
            player_name == "null" ? std::nullopt : std::optional<std::string>(player_name),
            substituted_player_name == "null" ? std::nullopt : std::optional<std::string>(substituted_player_name),
            shot_type == "null" ? std::nullopt : std::optional<std::string>(shot_type),
            assist_player == "null" ? std::nullopt : std::optional<std::string>(assist_player),
            rebound_type == "null" ? std::nullopt : std::optional<std::string>(rebound_type),
            coordinate_x == "null" ? std::nullopt : std::optional<double>(std::stod(coordinate_x)),
            coordinate_y == "null" ? std::nullopt : std::optional<double>(std::stod(coordinate_y)),
            time_seconds == "null" ? std::nullopt : std::optional<double>(std::stod(time_seconds))
        );
    }
}

signed main() {
    Strategy strat;
    std::queue<std::unique_ptr<Event>> events;
    std::ifstream file("../trading/market_data");
    if(!file) {
        std::cerr << "Cannot open \"market_data\" file" << '\n';
        return 0;
    }
    std::string buffer;
    while(std::getline(file, buffer)) {
        events.push(parseEvent(buffer));
    }
    std::vector<std::unique_ptr<Strategy>> strategies;
    strategies.push_back({std::make_unique<Strategy>()});
    StrategiesOrchestrator orchestrator(std::move(strategies), std::move(events));

    clock_t start = std::clock();
    orchestrator.runStrategies();
    clock_t end = std::clock();

    double duration = double(end - start) / CLOCKS_PER_SEC;
    std::cout << std::setprecision(7) << "Duration: " << duration << '\n';
}