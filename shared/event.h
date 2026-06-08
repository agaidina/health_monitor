//
// Created by Boyarchuk, Oleg on 30.05.2026.
//

#pragma once
#include <string>

#include "nlohmann/json.hpp"

struct Event {
    std::string   event_id            {};
    std::string   condition_id        {};
    int           event_code          {};
    std::string   severity            {};
    bool          severity_escalated  {false};
    std::string   state               {};
    std::string   first_seen_ts       {};
    std::string   raise_requested_ts  {};
    std::string   raise_reported_ts   {};
    std::string   last_update_ts      {};
    std::string   clear_requested_ts  {};
    std::string   clear_reported_ts   {};
    bool          raise_reported      {false};
    bool          clear_reported      {false};
    std::string   details             {};
};

inline void to_json(nlohmann::json& j, const Event& e) {
    j["event_id"]            = e.          event_id;
    j["condition_id"]        = e.      condition_id;
    j["event_code"]          = e.        event_code;
    j["severity"]            = e.          severity;
    j["state"]               = e.             state;
    j["first_seen_ts"]       = e.     first_seen_ts;
    j["raise_requested_ts"]  = e.raise_requested_ts;
    j["raise_reported_ts"]   = e. raise_reported_ts;
    j["last_update_ts"]      = e.    last_update_ts;
    j["clear_requested_ts"]  = e.clear_requested_ts;
    j["clear_reported_ts"]   = e. clear_reported_ts;
    j["raise_reported"]      = e.    raise_reported;
    j["clear_reported"]      = e.    clear_reported;
    j["details"]             = e.           details;
}

inline void from_json(const nlohmann::json& j, Event& e) {
    e.event_id            = j.value("event_id",            "");
    e.condition_id        = j.value("condition_id",        "");
    e.event_code          = j.value("event_code",          0);
    e.severity            = j.value("severity",            "");
    e.state               = j.value("state",               "");
    e.first_seen_ts       = j.value("first_seen_ts",       "");
    e.raise_requested_ts  = j.value("raise_requested_ts",  "");
    e.raise_reported_ts   = j.value("raise_reported_ts",   "");
    e.last_update_ts      = j.value("last_update_ts",      "");
    e.clear_requested_ts  = j.value("clear_requested_ts",  "");
    e.clear_reported_ts   = j.value("clear_reported_ts",   "");
    e.raise_reported      = j.value("raise_reported",      false);
    e.clear_reported      = j.value("clear_reported",      false);
    e.details             = j.value("details",             "");
}