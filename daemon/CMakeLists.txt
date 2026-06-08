add_executable(daemon main.cpp
        daemon_data.cpp
        config_reader.cpp
        metric_reader.cpp
        metric_normalizer.cpp
        metric_qualifier.cpp
        event_engine.cpp
        activity_data_manager.h
        http_reporter.h
        activity_data_manager.cpp
        logger.h
        http_reporter.cpp
        daemon.cpp
)

target_link_libraries(daemon PRIVATE shared)

target_compile_options(daemon PRIVATE -Wall -Wextra)