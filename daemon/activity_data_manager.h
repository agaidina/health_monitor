//
// Created by Boyarchuk, Oleg on 31.05.2026.
//

#pragma once
#include <string>
#include <map>
#include "event.h"

class ActivityDataManager {
public:
    explicit ActivityDataManager(const std::string& path_to_state, const std::string& path_to_events, std::map<std::string, Event>& events);
    void save_state(const std::map<std::string, Event>& events) const;
    void log_events(const std::map<std::string, Event>& events) const;
    void cleanup_events(std::map<std::string, Event>& events);
private:
    std::string state_path{};
    std::string events_path{};
    void file_size_monitor();
};
