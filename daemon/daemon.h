//
// Created by Boyarchuk, Oleg on 31.05.2026.
//

#pragma once
#include <atomic>
#include <csignal>
#include <iostream>
#include <thread>

#include "daemon_data.h"
#include "config_reader.h"
#include "metric_reader.h"
#include "metric_normalizer.h"
#include "metric_qualifier.h"
#include "event.h"
#include "event_engine.h"
#include "activity_data_manager.h"
#include "http_reporter.h"
#include "logger.h"

class Daemon {
public:
    explicit Daemon();
    void run();
    static void signal_handler(int);
    void set_runner(std::atomic<bool>& running_);
private:
    DataCreator data;
    ConfigReader config;
    MetricReader reader;
    MetricNormalizer normalizer;
    MetricQualifier qualifier;
    EventEngine event_engine;
    ActivityDataManager activity_data_manager;
    HttpReporter http_reporter;
    static std::atomic<bool> running;
};

