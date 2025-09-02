#pragma once

#include <spdlog/spdlog.h>

extern std::shared_ptr<spdlog::logger> g_logger;

void init_global_logger(const std::string& log_file);