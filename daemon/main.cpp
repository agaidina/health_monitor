//
// Created by Boyarchuk, Oleg on 27.05.2026.
//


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
#include "daemon.h"
#include "http_reporter.h"
#include "logger.h"


int main() {
    Logger::info("Daemon started");
    Daemon daemon;
    daemon.run();
    return 0;
}
