//
// Created by Boyarchuk, Oleg on 31.05.2026.
//

#include "activity_data_manager.h"
#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>
#include "logger.h"

using json = nlohmann::json;

ActivityDataManager::ActivityDataManager(const std::string& path_to_state, const std::string& path_to_events, std::map<std::string, Event>& events) {
    state_path = path_to_state;
    events_path = path_to_events;

    if (std::ifstream f(state_path); !f) {
        json empty_state_array {
                    {"events",json::array()}
        };
        std::ofstream out(state_path);
        out << empty_state_array.dump(2);
    }
    else{
        json state{};
        try {
            state = json::parse(f);
        } catch (const nlohmann::json::parse_error& e) {
            Logger::error("[ActivityDataManager] state.json parse error: " + std::string(e.what()));
            return;
        }
        try {
            state = state.at("events");
        } catch (const nlohmann::json::out_of_range&) {
            Logger::error("state.json missing 'events' key in " + state_path);
            return;
        }
        for (auto & event : state) {
            try {
                events[event.at("condition_id").get<std::string>()] = event;
            } catch (const nlohmann::json::out_of_range& e) {
                Logger::error("condition_id not found in event at index: " + std::string(e.what()));
                return;
            }
        }
    }

    if (std::ifstream f(events_path); !f) {
        std::ofstream out(events_path);
    }
}

void ActivityDataManager::save_state(const std::map<std::string, Event>& events) const {
    json state_array {
        {"events",json::array()}
    };
    for (const auto& [key, event] : events) {
        state_array["events"].push_back(event);
    }
    std::string tmp = state_path + ".tmp";
    std::ofstream out(tmp);
    if (!out) {
        Logger::error("[ActivityDataManager] cannot open state log: " + state_path);
        return;
    }
    out << state_array.dump(2);
    out.close();
    std::filesystem::rename(tmp, state_path);
}

void ActivityDataManager::log_events(const std::map<std::string, Event>& events) const {
    std::ofstream out(events_path, std::ios::app);
    if (!out) {
        Logger::error("[ActivityDataManager] cannot open events log: " + events_path);
        return;
    }
    if (!events.empty()) {
        for (const auto& [key, event] : events) {
            if (event.raise_requested_ts.empty()) {
                json new_event{
                        {"event_id",     event.event_id},
                        {"condition_id", event.condition_id},
                        {"transition",   event.state},
                        {"first_seen_ts",event.first_seen_ts},
                        {"latest_update",event.last_update_ts}
                };
                out << new_event.dump() << '\n';
            }
            if (event.state == "CLEAR_REQUESTED" && event.clear_requested_ts.empty()) {
                json new_event{
                    {"event_id",     event.event_id},
                    {"condition_id", event.condition_id},
                    {"transition",   event.state},
                    {"first_seen_ts",event.first_seen_ts},
                    {"latest_update",event.last_update_ts}
                };
                out << new_event.dump() << '\n';
            }
            // if (event.severity_escalated) {
            //     event.details = event.details + "SEVERITY_ESCALATED";
            //     json new_event{event};
            //     std::ofstream out(events_path, std::ios::app);
            //     out << new_event.dump() << '\n';
            // }
        }
    }
    if (std::filesystem::file_size(events_path) > 65536) {
        std::ofstream truncate(events_path);
        truncate << "{\"message\": \"log truncated due to size limit\"}\n";
        if (!truncate) {
            Logger::error("[ActivityDataManager] cannot open events log: " + events_path);
        }
    }
}