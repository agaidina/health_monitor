//
// Created by Boyarchuk, Oleg on 20.03.2026.
//

#include "metric_qualifier.h"
#include <fstream>
#include <iostream>
#include <memory>

#include "logger.h"

// ── CompareRange ────────────────────────────────────────────────────

void CompareRange::compare(system_metric& system_value, const config_metric& config_value) {
    if (config_value.bad_min_value != config_value.bad_max_value && config_value.marginal_min_value != config_value.marginal_max_value && config_value.good_min_value != config_value.good_max_value) {
        if (system_value.system_metric_value > config_value.bad_min_value) {
            system_value.system_metric_health_state = HealthState::Bad;
            Logger::info(system_value.system_metric_name + " is bad");
        }
        else if (system_value.system_metric_value > config_value.marginal_min_value && system_value.system_metric_value <= config_value.marginal_max_value) {
            system_value.system_metric_health_state = HealthState::Marginal;
            Logger::info(system_value.system_metric_name + " is marginal");
        }
        else if (system_value.system_metric_value <= config_value.good_max_value) {
            system_value.system_metric_health_state = HealthState::Good;
            Logger::info(system_value.system_metric_name + " is good");
        }
        else {
            Logger::info(system_value.system_metric_name + " is not found");
        }
    }
    else {
        Logger::error(config_value.config_metric_name + " metric threshold is NotDefined");
        system_value.system_metric_health_state = HealthState::NotDefined;
    }
}

// ── CompareState ────────────────────────────────────────────────────

void CompareState::compare(system_metric& system_value, const config_metric& config_value) {
    if ( config_value.config_bad_state != config_value.config_good_state) {
        if (system_value.system_metric_state == config_value.config_bad_state) {
        system_value.system_metric_health_state = HealthState::Bad;
        Logger::info(system_value.system_metric_name + " is bad");
        }
        else if (system_value.system_metric_state == config_value.config_good_state) {
        system_value.system_metric_health_state = HealthState::Good;
        Logger::info(system_value.system_metric_name + " is good");
        }
        else {
        Logger::info(system_value.system_metric_name + " is not found");
        }
    }
    else {
        Logger::error(config_value.config_metric_name + " metric threshold is NotDefined");
        system_value.system_metric_health_state = HealthState::NotDefined;
    }
}

// ── QualifiersFactory ──────────────────────────────────────────────────

void QualifiersFactory::get_comparators(const std::vector<config_metric>& config, std::map<MetricTreatProperties, std::unique_ptr<ICompare>>& comparators_map) {
    for (const auto& metric : config) {
        switch (const auto& source = metric.metric_treat_properties) {
            default:
            case MetricTreatProperties::NotDefined:
                continue;
            case MetricTreatProperties::FileAndRange:
            case MetricTreatProperties::CommandAndRange:
                if (comparators_map.find(source) == comparators_map.end()) {
                    comparators_map[source] = std::make_unique<CompareRange>();
                }
                break;
            case MetricTreatProperties::FileAndState:
            case MetricTreatProperties::CommandAndState:
                if (comparators_map.find(source) == comparators_map.end()) {
                    comparators_map[source] = std::make_unique<CompareState>();
                }
                break;
        }
    }
}

// ── MetricQualifier ─────────────────────────────────────────────────

MetricQualifier::MetricQualifier(const std::vector<config_metric>& config, std::vector<stable_snapshot>& stable_snapshot) {
    stable_snapshot.resize(config.size());
}

void MetricQualifier::qualify(const std::vector<config_metric>& config, std::vector<system_metric>& system_metrics){
    for (size_t i = 0; i < config.size(); ++i) {
        if (auto action = comparators.find(config[i].metric_treat_properties); action != comparators.end()) {
            action->second->compare(system_metrics[i], config[i]);
        }
    }
}

