//
// Created by Boyarchuk, Oleg on 30.05.2026.
//


#include "event_engine.h"
#include <ctime>

void EventEngine::process(const std::vector<system_metric>& system_value) {
    for (size_t i = 0; i < system_value.size(); ++i) {
        auto& metric = system_value[i];
        switch (metric.system_metric_health_state) {
            case HealthState::NotDefined:
                break;
            case HealthState::Good:
                if (events.find(metric.system_metric_name) != events.end()) {
                    events[metric.system_metric_name].last_update_ts = get_iso_timestamp();
                    if (events[metric.system_metric_name].state == "ACTIVE") {
                        events[metric.system_metric_name].state = "CLEAR_REQUESTED";
                        events[metric.system_metric_name].severity_escalated = false;
                    }
                }
                break;
            case HealthState::Marginal:
            case HealthState::Bad: {
                if (events.find(metric.system_metric_name) == events.end() || events[metric.system_metric_name].state == "CLEAR_REQUESTED") {
                    generate_event(metric);
                    events[metric.system_metric_name].last_update_ts = get_iso_timestamp();
                }
                else {
                    events[metric.system_metric_name].last_update_ts = get_iso_timestamp();
                    if (events[metric.system_metric_name].severity != string_healthState(metric.system_metric_health_state)) {
                        events[metric.system_metric_name].severity = string_healthState(metric.system_metric_health_state);
                        events[metric.system_metric_name].event_code = static_cast<int>(metric.system_metric_health_state);
                        events[metric.system_metric_name].details = events[metric.system_metric_name].details + "; Status changed to = " + string_healthState(metric.system_metric_health_state);
                        events[metric.system_metric_name].severity_escalated = true;
                    }
                    else {
                        events[metric.system_metric_name].severity_escalated = false;
                    }
                }
                break;
            }
        }
    }
}

std::string EventEngine::get_unique_id(const std::string& metric_name) {
    const auto ts = std::chrono::system_clock::now().time_since_epoch().count();
    std::string event_id = metric_name + "_" + std::to_string(ts);
    return event_id;
}

std::string EventEngine::get_iso_timestamp() {
    const std::time_t now = std::time(nullptr);
    const std::tm* tm_info = std::localtime(&now);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S", tm_info);
    std::string timestamp = buf;

    return timestamp;
}

std::string EventEngine::string_healthState(const HealthState& state) {
    switch (state) {
        case HealthState::Good:     return "good";
        case HealthState::Marginal: return "marginal";
        case HealthState::Bad:      return "bad";
        default:                    return "unknown";
    }
}

void EventEngine::generate_event(const system_metric& metric) {
    Event new_event{};
    new_event.event_id = get_unique_id(metric.system_metric_name);
    new_event.condition_id = metric.system_metric_name;
    new_event.event_code = static_cast<int>(metric.system_metric_health_state);
    new_event.severity = string_healthState(metric.system_metric_health_state);
    new_event.details = "Status = " + string_healthState(metric.system_metric_health_state);
    new_event.state = "ACTIVE";
    new_event.first_seen_ts = get_iso_timestamp();
    events[metric.system_metric_name] = new_event;
}

