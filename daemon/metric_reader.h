//
// Created by Boyarchuk, Oleg on 20.03.2026.
//

#pragma once

#include <map>
#include <vector>
#include "daemon_data.h"

class ICollect {
public:
    virtual ~ICollect() = default;
    virtual void collect(const config_metric&, unparsed_system_metric&) = 0;
};


class ReadFromPath : public ICollect {
public:
    void collect(const config_metric&, unparsed_system_metric&) override;
};


class ReadFromCommand : public ICollect {
public:
    void collect(const config_metric&, unparsed_system_metric&) override;
};


class CollectorFactory {
public:
    static void get_collectors(const std::vector<config_metric>& config, std::map<MetricTreatProperties, std::unique_ptr<ICollect>>& collector_map);
};



class MetricReader {
public:
    explicit MetricReader(const std::vector<config_metric>& config, std::vector<unparsed_system_metric>& unparsed_metrics);
    void read (const std::vector<config_metric>& config, std::vector<unparsed_system_metric>& unparsed_metrics);
    std::map<MetricTreatProperties, std::unique_ptr<ICollect>> collectors;
};

