#include "spdlog/spdlog.h"
#include "spdlog/sinks/stdout_color_sinks.h"
#include "spdlog/sinks/basic_file_sink.h"

#include "logger.h"

std::shared_ptr<spdlog::logger> g_logger;

void init_global_logger(const std::string& log_file) {
    auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    auto file_sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(log_file, true);

    // g_logger = spdlog::basic_logger_mt("basic_logger", log_file);

    g_logger = std::make_shared<spdlog::logger>("multi_sink", 
        spdlog::sinks_init_list{console_sink, file_sink});
    g_logger->set_pattern("[%Y-%m-%d %H:%M:%S] [thread %t] %v");
    g_logger->set_level(spdlog::level::info);

    spdlog::set_default_logger(g_logger);
}