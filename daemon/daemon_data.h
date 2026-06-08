//
// Created by Boyarchuk, Oleg on 20.03.2026.
//
#pragma once
#include <string>
#include <vector>
#include <nlohmann/json.hpp>
using json = nlohmann::json;

enum class MetricTreatProperties {
    NotDefined = 0,
    FileAndRange = 1,
    FileAndState = 2,
    CommandAndRange = 3,
    CommandAndState = 4
};

enum class MetricSource {
    NotDefined = 0,
    CpuTemp = 11,
    LoadAvg = 12,
    MemInfo = 13,
    Df_k = 14,
    Ip_jAddrWlan = 15,
    Ip_jAddrEth = 16
};

enum class MetricUnitProperties {
    NotDefined = 0,
    MillidegreeCelsius = 21,
    MillidegreeFahrenheit = 22,
    Kilobytes = 23,
    Megabytes = 24,
    Double = 25,
    State = 26
};

enum class MetricNormalizeProperties {
    NotDefined = 0,
    Celsius = 31,
    Fahrenheit = 32,
    Percentage = 33,
    Double = 34,
    Bool = 35
};


enum class HealthState {
    NotDefined = 0,
    Good = 41,
    Marginal = 42,
    Bad = 43
};

struct config_metric {
    std::string                config_metric_name{};
    std::string                         data_path{};
    std::string                      data_command{};

    //write down pointer to required functions instead of enums

    MetricTreatProperties         metric_treat_properties{};
    MetricUnitProperties           metric_unit_properties{};
    MetricNormalizeProperties metric_normalize_properties{};
    MetricSource                            metric_source{};

    double                          bad_max_value{};
    double                          bad_min_value{};
    double                     marginal_max_value{};
    double                     marginal_min_value{};
    double                         good_max_value{};
    double                         good_min_value{};

    bool                        config_good_state{};
    bool                         config_bad_state{};
};

struct unparsed_system_metric {
    std::string           unparsed_output{};
};

struct extracted_system_metric {
    double                         single_number{};
    std::vector<double>         extracted_numbers{};
    std::string                   extracted_value{};
};

struct system_metric {
    std::string                system_metric_name{};
    double                    system_metric_value{};
    bool                      system_metric_state{};
    HealthState        system_metric_health_state{};
};

struct stable_snapshot {
    std::string                system_metric_name{};
    double                    system_metric_value{};
    bool                      system_metric_state{};
};

class DataCreator {
public:
    std::vector<config_metric> config{};
    std::vector<unparsed_system_metric> unparsed{};
    std::vector<extracted_system_metric> extracted{};
    std::vector<system_metric> system{};
    std::vector<stable_snapshot> stable{};
};
