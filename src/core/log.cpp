
#include "log/log.h"
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

std::shared_ptr<spdlog::logger> Log::s_core_logger_;
std::shared_ptr<spdlog::logger> Log::s_client_logger_;

void Log::init()
{
    std::vector<spdlog::sink_ptr> logSinks;
    auto                          console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    console_sink->set_color_mode(spdlog::color_mode::always);
    logSinks.emplace_back(console_sink);
    // logSinks.emplace_back(std::make_shared<spdlog::sinks::basic_file_sink_mt>("Hazel.log", true));

    logSinks[0]->set_pattern("%^[%T] %n: %v%$");
    // logSinks[1]->set_pattern("[%T] [%l] %n: %v");

    s_core_logger_ = std::make_shared<spdlog::logger>("HAZEL", begin(logSinks), end(logSinks));
    spdlog::register_logger(s_core_logger_);
    s_core_logger_->set_level(spdlog::level::trace);
    s_core_logger_->flush_on(spdlog::level::trace);

    s_client_logger_ = std::make_shared<spdlog::logger>("APP", begin(logSinks), end(logSinks));
    spdlog::register_logger(s_client_logger_);
    s_client_logger_->set_level(spdlog::level::trace);
    s_client_logger_->flush_on(spdlog::level::trace);
}
