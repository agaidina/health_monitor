//
// Created by Boyarchuk, Oleg on 20.03.2026.
//

#include <fstream>
#include <iostream>
#include <memory>
#include "metric_normalizer.h"
#include "logger.h"


// ── ExtractFromCpuTemp ──────────────────────────────────────────────

void ExtractFromCpuTemp::extract(const unparsed_system_metric& unparsed_metric, extracted_system_metric& extracted_metric) {
    if (unparsed_metric.unparsed_output.empty()) {
        Logger::error("Empty unparsed output for CPU temp");
        extracted_metric.single_number = 0.0;
    }
    else {
        try {
            extracted_metric.single_number = std::stod(unparsed_metric.unparsed_output);
        } catch (const std::invalid_argument& e) {
            Logger::error("[MetricExtractor] cannot parse value");
            extracted_metric.single_number = 0.0;
        }
    }
}

// ── ExtractFromLoadAvg ──────────────────────────────────────────────

void ExtractFromLoadAvg::extract(const unparsed_system_metric& unparsed_metric, extracted_system_metric& extracted_metric) {
    if (unparsed_metric.unparsed_output.empty()) {
        Logger::error("Empty unparsed output for LoadAvg");
        extracted_metric.single_number = 0.0;
    }
    else {
        try {
            extracted_metric.single_number = std::stod(unparsed_metric.unparsed_output);
        } catch (const std::invalid_argument& e) {
            Logger::error("[MetricExtractor] cannot parse value");
            extracted_metric.single_number = 0.0;
        }
    }
}

// ── ExtractFromMemInfo ──────────────────────────────────────────────

void ExtractFromMemInfo::extract(const unparsed_system_metric& unparsed_metric, extracted_system_metric& extracted_metric) {
    if (unparsed_metric.unparsed_output.empty()) {
        Logger::error("Empty unparsed output for MemInfo");
        extracted_metric.extracted_numbers = {0.0, 1.0};
    }
    else {
        std::istringstream blob(unparsed_metric.unparsed_output);
        std::string mem_name_container;
        double mem_value {};
        std::string mem_unit;
        double mem_total {}, mem_available {};
        while (blob >> mem_name_container >> mem_value >> mem_unit) {
            if (mem_name_container == "MemTotal:")
                mem_total = mem_value;
            if (mem_name_container == "MemAvailable:")
                mem_available = mem_value;
        }
        if (mem_total == 0.0) {
            Logger::error("[MetricExtractor] cannot parse MemInfo/MemAvialble, defaulting to 1.0");
            extracted_metric.extracted_numbers = {0.0, 1.0};
        }
        else {
            extracted_metric.extracted_numbers = {mem_total - mem_available, mem_total};
        }
    }
}

// ── ExtractFromDfK ──────────────────────────────────────────────────

void ExtractFromDfK::extract(const unparsed_system_metric& unparsed_metric, extracted_system_metric& extracted_metric) {
    if (unparsed_metric.unparsed_output.empty()) {
        Logger::error("Empty unparsed output for Df -k ");
        extracted_metric.extracted_numbers = {0.0, 0.0};
    }
    else {
        std::istringstream blob(unparsed_metric.unparsed_output);
        std::string garbage{};
        std::getline(blob, garbage); // skip header line
        std::string filesystem{}, mount{};
        double blocks{}, used{}, available{};
        std::string usage_percentage{};
        while (blob >> filesystem >> blocks >> used >> available >> usage_percentage >> mount) {
            if (filesystem == "/dev/mmcblk0p2") {
                extracted_metric.extracted_numbers = {used, used + available};
            }
        }
    }
}

// ── ExtractFromIpJAddrWlan ──────────────────────────────────────────

void ExtractFromIpJAddrWlan::extract(const unparsed_system_metric& unparsed_metric, extracted_system_metric& extracted_metric) {
    if (unparsed_metric.unparsed_output.empty()) {
        Logger::error("Empty unparsed output for Ip J addr");
    }
    else {
        json blob{};
        try {
            blob = json::parse(unparsed_metric.unparsed_output);
        } catch (const nlohmann::json::parse_error& e) {
            Logger::error("Invalid Json from Ip J addr");
            return;
        }
        for (const auto & j : blob) {
            if (j.value("ifname", "") == "wlan0") {
                extracted_metric.extracted_value = j.value("operstate", "UNDEFINED");
            }
        }
    }
}

// ── ExtractFromIpJAddrEth ───────────────────────────────────────────

void ExtractFromIpJAddrEth::extract(const unparsed_system_metric& unparsed_metric, extracted_system_metric& extracted_metric) {
    if (unparsed_metric.unparsed_output.empty()) {
        Logger::error("Empty unparsed output");
    }
    else {
        json blob{};
        try {
            blob = json::parse(unparsed_metric.unparsed_output);
        } catch (const nlohmann::json::parse_error& e) {
            Logger::error("Invalid Json from Ip J addr");
            return;
        }
        for (const auto & j : blob) {
            if (j.value("ifname", "") == "eth0") {
                extracted_metric.extracted_value = j.value("operstate", "UNDEFINED");
            }
        }
    }
}

// ── ExtractorFactory ────────────────────────────────────────────────

void ExtractorFactory::get_extractors(const std::vector<config_metric>& config, std::map<MetricSource, std::unique_ptr<IExtract>>& extractors_map) {
    for (const auto& metric : config) {
        switch (const auto& source = metric.metric_source) {
            default:
            case MetricSource::NotDefined:
                continue;
            case MetricSource::CpuTemp:
                if (extractors_map.find(source) == extractors_map.end()) {
                    extractors_map[source] = std::make_unique<ExtractFromCpuTemp>();
                }
                break;
            case MetricSource::LoadAvg:
                if (extractors_map.find(source) == extractors_map.end()) {
                    extractors_map[source] = std::make_unique<ExtractFromLoadAvg>();
                }
                break;
            case MetricSource::MemInfo:
                if (extractors_map.find(source) == extractors_map.end()) {
                    extractors_map[source] = std::make_unique<ExtractFromMemInfo>();
                }
                break;
            case MetricSource::Df_k:
                if (extractors_map.find(source) == extractors_map.end()) {
                    extractors_map[source] = std::make_unique<ExtractFromDfK>();
                }
                break;
            case MetricSource::Ip_jAddrWlan:
                if (extractors_map.find(source) == extractors_map.end()) {
                    extractors_map[source] = std::make_unique<ExtractFromIpJAddrWlan>();
                }
                break;
            case MetricSource::Ip_jAddrEth:
                if (extractors_map.find(source) == extractors_map.end()) {
                    extractors_map[source] = std::make_unique<ExtractFromIpJAddrEth>();
                }
                break;
        }
    }
}

// ── MillidegreeCelsiusToCelsius ─────────────────────────────────────

void MillidegreeCelsiusToCelsius::normalize(const extracted_system_metric& extracted_metric, system_metric& system_metric) {
    system_metric.system_metric_value = extracted_metric.single_number/1000;
}

// ── KilobytesToPercentage ───────────────────────────────────────────

void KilobytesToPercentage::normalize(const extracted_system_metric& extracted_metric, system_metric& system_metric) {
    if (extracted_metric.extracted_numbers.empty()) {
        Logger::error("Empty extracted value");
    }
    else {
        system_metric.system_metric_value = extracted_metric.extracted_numbers[0] / extracted_metric.extracted_numbers[1] * 100;
    }
}

// ── StringToBool ────────────────────────────────────────────────────

void StringToBool::normalize(const extracted_system_metric& extracted_metric, system_metric& system_metric) {
    if (extracted_metric.extracted_value.empty()) {
        Logger::error("Empty extracted value");
        system_metric.system_metric_state = false;
    }
    else {
        if (extracted_metric.extracted_value == "UP") {
            system_metric.system_metric_state = true;
        }
        else if (extracted_metric.extracted_value == "DOWN") {
            system_metric.system_metric_state = false;
        }
    }
}

// ── DoubleToDouble ──────────────────────────────────────────────────

void DoubleToDouble::normalize(const extracted_system_metric& extracted_metric, system_metric& system_metric) {
    system_metric.system_metric_value = extracted_metric.single_number;
}

// ── NormalizerFactory ───────────────────────────────────────────────

void NormalizerFactory::get_normalizers(const std::vector<config_metric>& config, std::map<MetricSource, std::unique_ptr<INormalize>>& normalizers_map) {
    for (const auto& metric : config) {
        const auto& source = metric.metric_source;
        if (normalizers_map.find(source) != normalizers_map.end())
            continue;
        if (metric.metric_unit_properties == MetricUnitProperties::MillidegreeCelsius && metric.metric_normalize_properties == MetricNormalizeProperties::Celsius)
            normalizers_map[source] = std::make_unique<MillidegreeCelsiusToCelsius>();
        else if (metric.metric_unit_properties == MetricUnitProperties::Kilobytes && metric.metric_normalize_properties == MetricNormalizeProperties::Percentage)
            normalizers_map[source] = std::make_unique<KilobytesToPercentage>();
        else if (metric.metric_unit_properties == MetricUnitProperties::Double && metric.metric_normalize_properties == MetricNormalizeProperties::Double)
            normalizers_map[source] = std::make_unique<DoubleToDouble>();
        else if (metric.metric_unit_properties == MetricUnitProperties::State && metric.metric_normalize_properties == MetricNormalizeProperties::Bool)
            normalizers_map[source] = std::make_unique<StringToBool>();
    }
}

// ── MetricNormalizer ────────────────────────────────────────────────

MetricNormalizer::MetricNormalizer(const std::vector<config_metric>& config, std::vector<extracted_system_metric>& extracted_metrics, std::vector<system_metric>& system_metrics) {
    extracted_metrics.resize(config.size());
    system_metrics.resize(config.size());
}

void MetricNormalizer::extract(const std::vector<config_metric>& config, const std::vector<unparsed_system_metric>& unparsed_metrics, std::vector<extracted_system_metric>& extracted_metrics) {
    for (size_t i = 0; i < config.size(); i++) {
        if (auto action = extractors.find(config[i].metric_source); action != extractors.end()) {
            action->second->extract(unparsed_metrics[i], extracted_metrics[i]);
        }
    }
}

void MetricNormalizer::normalize(const std::vector<config_metric>& config, const std::vector<extracted_system_metric>& extracted_metrics, std::vector<system_metric>& system_metrics) {
    for (size_t i = 0; i < config.size(); i++) {
        system_metrics[i].system_metric_name = config[i].config_metric_name;
        if (auto action = normalizers.find(config[i].metric_source); action != normalizers.end()) {
            action->second->normalize(extracted_metrics[i], system_metrics[i]);
        }
    }
}



