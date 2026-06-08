//
// Created by Boyarchuk, Oleg on 20.03.2026.
//

#pragma once

#include <map>
#include <vector>
#include "daemon_data.h"

class IExtract {
public:
    virtual ~IExtract () = default;
    virtual void extract(const unparsed_system_metric&, extracted_system_metric&) = 0;
};

class ExtractFromCpuTemp : public IExtract {
public:
    void extract(const unparsed_system_metric&, extracted_system_metric&) override;
};

class ExtractFromLoadAvg : public IExtract {
public:
    void extract(const unparsed_system_metric&, extracted_system_metric&) override;
};

class ExtractFromMemInfo : public IExtract {
public:
    void extract(const unparsed_system_metric&, extracted_system_metric&) override;
};

class ExtractFromDfK : public IExtract {
public:
    void extract(const unparsed_system_metric&, extracted_system_metric&) override;
};

class ExtractFromIpJAddrWlan : public IExtract {
public:
    void extract(const unparsed_system_metric&, extracted_system_metric&) override;
};

class ExtractFromIpJAddrEth: public IExtract {
public:
    void extract(const unparsed_system_metric&, extracted_system_metric&) override;
};

class ExtractorFactory {
public:
    static void get_extractors(const std::vector<config_metric>& config, std::map<MetricSource, std::unique_ptr<IExtract>>& extractors_map);
};

class INormalize {
public:
    virtual ~INormalize() = default;
    virtual void normalize (const extracted_system_metric&, system_metric&) = 0;
};

class MillidegreeCelsiusToCelsius : public INormalize {
public:
    void normalize (const extracted_system_metric&, system_metric&) override;
};

class KilobytesToPercentage : public INormalize {
public:
    void normalize (const extracted_system_metric&, system_metric&) override;
};

class StringToBool : public INormalize {
public:
    void normalize (const extracted_system_metric&, system_metric&) override;
};

class DoubleToDouble : public INormalize {
public:
    void normalize (const extracted_system_metric&, system_metric&) override;
};

class NormalizerFactory {
public:
    static void get_normalizers(const std::vector<config_metric>& config, std::map<MetricSource, std::unique_ptr<INormalize>>& normalizers_map);
};




class MetricNormalizer {
public:
    explicit MetricNormalizer(const std::vector<config_metric>& config, std::vector<extracted_system_metric>& extracted_metrics, std::vector<system_metric>& system_metrics);
    void extract (const std::vector<config_metric>& config, const std::vector<unparsed_system_metric>& unparsed_metrics, std::vector<extracted_system_metric>& extracted_metrics);
    void normalize (const std::vector<config_metric>& config, const std::vector<extracted_system_metric>& extracted_metrics, std::vector<system_metric>& system_metrics);
    std::map<MetricSource, std::unique_ptr<IExtract>>                extractors;
    std::map<MetricSource, std::unique_ptr<INormalize>>             normalizers;
};