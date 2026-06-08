//
// Created by Boyarchuk, Oleg on 31.05.2026.
//

#pragma once
#include <string>
#include <map>
#include <httplib.h>
#include "event.h"

class HttpReporter {
public:
    explicit HttpReporter(const std::string& host, const int& port, const int& timeout_s);

    void deliver(std::map<std::string, Event>& events);
private:
    httplib::Client client;
    int timeout_s_;
    static std::string get_iso_timestamp();

};
