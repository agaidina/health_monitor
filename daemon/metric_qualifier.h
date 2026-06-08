//
// Created by Boyarchuk, Oleg on 20.03.2026.
//
#pragma once
#include <map>
#include <vector>
#include "daemon_data.h"

class ICompare {
public:
    virtual ~ICompare () = default;
    virtual void compare(system_metric&, const config_metric&) = 0;
};

class CompareRange : public ICompare {
public:
    void compare(system_metric&, const config_metric&) override;
};

class CompareState : public ICompare {
public:
    void compare(system_metric&, const config_metric&) override;
};


class QualifiersFactory {
public:
    static void get_comparators(const std::vector<config_metric>&, std::map<MetricTreatProperties, std::unique_ptr<ICompare>>&);
};


class MetricQualifier {
public:
    explicit MetricQualifier(const std::vector<config_metric>& config, std::vector<stable_snapshot>& stable_snapshot);
    void qualify(const std::vector<config_metric>& config, std::vector<system_metric>& system_metrics);
    std::map<MetricTreatProperties, std::unique_ptr<ICompare>>  comparators;
};
