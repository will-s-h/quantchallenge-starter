#pragma once
#include "Event.hpp"

class GameChange: virtual public Event {
private:
    std::string event_type;
    std::string home_away;
    int home_score;
    int away_score;
    std::optional<std::string> player_name;
    std::optional<std::string> substituted_player_name;
    std::optional<std::string> shot_type;
    std::optional<std::string> assist_player;
    std::optional<std::string> rebound_type;
    std::optional<double> coordinate_x;
    std::optional<double> coordinate_y;
    std::optional<double> time_seconds;
public: 
    GameChange(
        std::string event_type_, 
        std::string home_away_, 
        int home_score_, 
        float away_score_, 
        std::optional<std::string> player_name_,
        std::optional<std::string> substituted_player_name_,
        std::optional<std::string> shot_type_,
        std::optional<std::string> assist_player_,
        std::optional<std::string> rebound_type_,
        std::optional<double> coordinate_x_,
        std::optional<double> coordinate_y_,
        std::optional<double> time_seconds_) noexcept: event_type(event_type_), 
                                                       home_away(home_away_), 
                                                       home_score(home_score_), 
                                                       away_score(away_score_), 
                                                       player_name(player_name_), 
                                                       substituted_player_name(substituted_player_name_), 
                                                       shot_type(shot_type_), 
                                                       assist_player(assist_player_), 
                                                       rebound_type(rebound_type_), 
                                                       coordinate_x(coordinate_x_), 
                                                       coordinate_y(coordinate_y_), 
                                                       time_seconds(time_seconds_) {} 


    void triggerStrategies(std::vector<std::unique_ptr<Strategy>> &strategies) override {
        for(auto &strategy: strategies) {
            strategy->on_game_event_update(event_type, 
                                           home_away, 
                                           home_score, 
                                           away_score, 
                                           player_name, 
                                           substituted_player_name, 
                                           shot_type, 
                                           assist_player, 
                                           rebound_type, 
                                           coordinate_x, 
                                           coordinate_y, 
                                           time_seconds);
        }
    }
};