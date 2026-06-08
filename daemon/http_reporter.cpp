//
// Created by Boyarchuk, Oleg on 01.06.2026.
//

#include "http_reporter.h"

#include "logger.h"
#include "nlohmann/json.hpp"
using json = nlohmann::json;

HttpReporter::HttpReporter(const std::string& host, const int& port, const int& timeout_s) : client(host, port), timeout_s_(timeout_s) {
    client.set_connection_timeout(timeout_s_);
    client.set_read_timeout(timeout_s_);
}

void HttpReporter::deliver(std::map<std::string, Event> &events) {
    for (auto& [key, event] : events) {
        if (event.state == "ACTIVE" && event.raise_reported == false) {
            if (event.raise_requested_ts.empty()) {
                event.raise_requested_ts = get_iso_timestamp();
            }
            const auto& post_result = client.Post("/placeholder", json(event).dump(), "application/json");
            if (post_result && post_result->status == 200) {
                event.raise_reported = true;
                event.raise_reported_ts = get_iso_timestamp();
                Logger::info("Incident raised: " + event.event_id);
            }
            else {
                Logger::warn("Raise request failed: " + event.event_id + "; Will retry on next tick;");
            }
        }
        else if (event.state == "CLEAR_REQUESTED" && event.clear_reported == false) {
            if (event.clear_requested_ts.empty()) {
                event.clear_requested_ts = get_iso_timestamp();
            }
            const auto& post_result = client.Post("/placeholder", json(event).dump(), "application/json");
            if (post_result && post_result->status == 200) {
                event.clear_reported = true;
                event.clear_reported_ts = get_iso_timestamp();
                Logger::info("Incident cleared: " + event.event_id);
            }
            else {
                Logger::warn("Clear request failed: " + event.event_id + "; Will retry on next tick;");
            }
        }
    }
}


std::string HttpReporter::get_iso_timestamp() {
    const std::time_t now = std::time(nullptr);
    const std::tm* tm_info = std::localtime(&now);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S", tm_info);
    std::string timestamp = buf;
    return timestamp;
}