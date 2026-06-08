//
// Created by Boyarchuk, Oleg on 01.06.2026.
//
#include "daemon.h"

std::atomic<bool> Daemon::running{true};

Daemon::Daemon() :
config("/home/agaidina/system_metrics_config.json", data.config),
reader(data.config, data.unparsed),
normalizer(data.config, data.extracted, data.system),
qualifier(data.config, data.stable),
event_engine(),
activity_data_manager("/home/agaidina/state.json", "/home/agaidina/events.log.jsonl", event_engine.events),
http_reporter("192.168.1.224", 225, 1) {
    CollectorFactory::get_collectors(data.config, reader.collectors);
    ExtractorFactory::get_extractors(data.config, normalizer.extractors);
    NormalizerFactory::get_normalizers(data.config, normalizer.normalizers);
    QualifiersFactory::get_comparators(data.config, qualifier.comparators);
}

void Daemon::run() {
    std::signal(SIGTERM, signal_handler);
    while (running) {
        Logger::info("Tick: collecting raw metrics");
        reader.read(data.config, data.unparsed);
        normalizer.extract(data.config, data.unparsed, data.extracted);
        normalizer.normalize(data.config, data.extracted, data.system);
        qualifier.qualify(data.config, data.system);

        event_engine.process(data.system);
        activity_data_manager.save_state(event_engine.events);
        activity_data_manager.log_events(event_engine.events);
        http_reporter.deliver(event_engine.events);
        activity_data_manager.save_state(event_engine.events);
        // activity_data_manager.cleanup_events(event_engine.events);
        std::this_thread::sleep_for(std::chrono::seconds(10));
    }
    activity_data_manager.save_state(event_engine.events);
    Logger::info("daemon shutting down");
}


void Daemon::signal_handler(int) {
    running = false;
}