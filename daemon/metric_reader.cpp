//
// Created by Boyarchuk, Oleg on 20.03.2026.
//

#include <fstream>
#include <iostream>
#include <memory>
#include "metric_reader.h"
#include "logger.h"

// ── ReadFromPath ────────────────────────────────────────────────────

void ReadFromPath::collect(const config_metric& config_value, unparsed_system_metric& unparsed_metrics) {
    std::ifstream blob(config_value.data_path);
    if (!blob) {
        Logger::error("[MetricReader] cannot read file: " + config_value.data_path);
        unparsed_metrics.unparsed_output = "";
        return;
    }
    unparsed_metrics.unparsed_output = std::string(std::istreambuf_iterator<char>(blob), std::istreambuf_iterator<char>());
}

// ── ReadFromCommand ─────────────────────────────────────────────────

void ReadFromCommand::collect(const config_metric& config_value, unparsed_system_metric& unparsed_metrics) {
    FILE* pipe = popen(config_value.data_command.c_str(), "r");
    if (!pipe) {
        Logger::error("[MetricReader] cannot run command: " + config_value.data_command);
        unparsed_metrics.unparsed_output = "";
        return;
    }
    char buf[256];
    unparsed_metrics.unparsed_output.clear();
    while (fgets(buf, sizeof(buf), pipe)) {
        unparsed_metrics.unparsed_output += buf;
    }
    pclose(pipe);
    if (unparsed_metrics.unparsed_output.empty()) {
        Logger::error("[MetricReader] command produced no output: " + config_value.data_command);
    }
}

// ── CollectorFactory ────────────────────────────────────────────────
void CollectorFactory::get_collectors(const std::vector<config_metric>& config, std::map<MetricTreatProperties, std::unique_ptr<ICollect>>& collector_map) {
    for (const auto& metric : config) {
        switch (const auto& source = metric.metric_treat_properties) {
            default:
            case MetricTreatProperties::NotDefined:
                continue;
            case MetricTreatProperties::FileAndState:
            case MetricTreatProperties::FileAndRange:
                if (collector_map.find(source) == collector_map.end()) {
                    collector_map[source] = std::make_unique<ReadFromPath>();
                }
                break;
            case MetricTreatProperties::CommandAndRange:
            case MetricTreatProperties::CommandAndState:
                if (collector_map.find(source) == collector_map.end()) {
                    collector_map[source] = std::make_unique<ReadFromCommand>();
                }
                break;
        }
    }
}


// ── MetricReader ────────────────────────────────────────────────────

MetricReader::MetricReader(const std::vector<config_metric>& config, std::vector<unparsed_system_metric>& unparsed_metrics) {
    unparsed_metrics.resize(config.size());
}


void MetricReader::read(const std::vector<config_metric>& config, std::vector<unparsed_system_metric>& unparsed_metrics){
    for (size_t i = 0; i < config.size(); ++i) {
        if (auto action = collectors.find(config[i].metric_treat_properties); action != collectors.end()) {
            action->second->collect(config[i], unparsed_metrics[i]);
        }
    }
}

