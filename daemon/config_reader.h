//
// Created by Boyarchuk, Oleg on 20.03.2026.
//
#pragma once

#include <vector>
#include <string>
#include "daemon_data.h"
#include <nlohmann/json.hpp>
using json = nlohmann::json;

class ConfigReader {

public:
    // make config reader separate static function
    explicit ConfigReader(const std::string& path,  std::vector<config_metric>& config_vector);
private:
    static void check_if_metric_covered(std::vector<config_metric>& metric);
    static void fill_in_range (config_metric& metric_to_update, const json& metric_to_check);
};