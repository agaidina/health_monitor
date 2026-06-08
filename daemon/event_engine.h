//
// Created by Boyarchuk, Oleg on 30.05.2026.
//

#pragma once
#include <map>
#include "event.h"
#include "config_reader.h"


class EventEngine {
public:
    std::map<std::string, Event> events{};
    void process(const std::vector<system_metric>& system_value);
private:
    bool loop_completed{false};
    static std::string get_unique_id(const std::string& metric_name);
    static std::string get_iso_timestamp();
    static std::string string_healthState (const HealthState& state);
    void generate_event(const system_metric& metric);
};
