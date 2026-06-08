//
// Created by Boyarchuk, Oleg on 20.03.2026.
//

#include "config_reader.h"
#include <fstream>
#include <iostream>

#include "logger.h"

using json = nlohmann::json;


ConfigReader::ConfigReader(const std::string& path,  std::vector<config_metric>& config_vector) {
    std::ifstream read_config_file(path);
    if (!read_config_file) {
        throw std::runtime_error("config file not found: " + path);
    }

    json blop{};
    try {
        blop = json::parse(read_config_file);
    } catch (const nlohmann::json::parse_error& e) {
        throw std::runtime_error("config parse error in " + path + ": " + e.what());
    }

    try {
        blop = blop.at("diagnostics");
    } catch (const nlohmann::json::out_of_range& e) {
        throw std::runtime_error("diagnostics is not present in config in file " + path + ". error: " + e.what());
    }

    config_vector.resize(blop.size());

    for (size_t i = 0; i < blop.size(); ++i) {
        try {
        const json& parse_block = blop[i];
        auto& metric {config_vector[i]};
        metric.metric_treat_properties = static_cast<MetricTreatProperties>(parse_block.at("treat_type").get<int>());
        switch (metric.metric_treat_properties) {
            default:
            case MetricTreatProperties::NotDefined:
                Logger::warn(parse_block.value("name", "[unnamed]") + " value is not defined, skipping");
                continue;
            case MetricTreatProperties::FileAndRange:
                metric.data_path = parse_block.at("source").at("path").get<std::string>();
                fill_in_range(metric, parse_block);
                break;
            case MetricTreatProperties::FileAndState:
                break;
            case MetricTreatProperties::CommandAndRange:
                metric.data_command = parse_block.at("source").at("command").get<std::string>();
                fill_in_range(metric, parse_block);
                break;
            case MetricTreatProperties::CommandAndState:
                metric.data_command = parse_block.at("source").at("command").get<std::string>();
                metric.config_bad_state = parse_block.at("checks").at("bad").at("state").get<bool>();
                metric.config_good_state = parse_block.at("checks").at("good").at("state").get<bool>();
                break;
        }
        metric.metric_source = static_cast<MetricSource>(parse_block.at("metric_source_id").get<int>());
        metric.metric_unit_properties = static_cast<MetricUnitProperties>(parse_block.at("source").at("unit").get<int>());
        metric.metric_normalize_properties = static_cast<MetricNormalizeProperties>(parse_block.at("source").at("normalize").get<int>());
        metric.config_metric_name = parse_block.at("name").get<std::string>();
        } catch (const nlohmann::json::out_of_range& e) {
            throw std::runtime_error("metric[" + std::to_string(i) + "]: " + e.what());
        }
    }
    check_if_metric_covered(config_vector);
    config_vector.resize(config_vector.size());
}

void ConfigReader::check_if_metric_covered(std::vector<config_metric>& metric) {
    for (size_t i = 0; i < metric.size(); ++i) {
        if (metric[i].data_path.empty() && metric[i].data_command.empty()) {
            metric.erase(metric.begin() + i);
            --i;
        }
    }
}

void ConfigReader::fill_in_range(config_metric& metric_to_update, const json& metric_to_check) {
    metric_to_update.bad_min_value = metric_to_check.at("checks").at("bad").at("min").get<double>();
    metric_to_update.bad_max_value = metric_to_check.at("checks").at("bad").at("max").get<double>();
    metric_to_update.marginal_min_value = metric_to_check.at("checks").at("marginal").at("min").get<double>();
    metric_to_update.marginal_max_value = metric_to_check.at("checks").at("marginal").at("max").get<double>();
    metric_to_update.good_min_value = metric_to_check.at("checks").at("good").at("min").get<double>();
    metric_to_update.good_max_value = metric_to_check.at("checks").at("good").at("max").get<double>();
}