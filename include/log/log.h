#pragma once

#include <spdlog/fmt/ostr.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

class Log
{
public:
    static void init();

    static std::shared_ptr<spdlog::logger>& getCoreLogger()
    {
        return s_core_logger_;
    }
    static std::shared_ptr<spdlog::logger>& getClientLogger()
    {
        return s_client_logger_;
    }

private:
    static std::shared_ptr<spdlog::logger> s_core_logger_;
    static std::shared_ptr<spdlog::logger> s_client_logger_;
};

//! CORE LOG MACRO

#define LOG_CORE_CRITICAL(...) ::Log::getCoreLogger()->critical(__VA_ARGS__)
#define LOG_CORE_ERROR(...) ::Log::getCoreLogger()->error(__VA_ARGS__)
#define LOG_CORE_WARN(...) ::Log::getCoreLogger()->warn(__VA_ARGS__)
#define LOG_CORE_INFO(...) ::Log::getCoreLogger()->info(__VA_ARGS__)
#define LOG_CORE_DEBUG(...) ::Log::getCoreLogger()->debug(__VA_ARGS__)
#define LOG_CORE_TRACE(...) ::Log::getCoreLogger()->trace(__VA_ARGS__)

//! CLIENT LOG MACRO

#define LOG_CRITICAL(...) ::Log::getClientLogger()->critical(__VA_ARGS__)
#define LOG_ERROR(...) ::Log::getClientLogger()->error(__VA_ARGS__)
#define LOG_WARN(...) ::Log::getClientLogger()->warn(__VA_ARGS__)
#define LOG_INFO(...) ::Log::getClientLogger()->info(__VA_ARGS__)
#define LOG_DEBUG(...) ::Log::getClientLogger()->debug(__VA_ARGS__)
#define LOG_TRACE(...) ::Log::getClientLogger()->trace(__VA_ARGS__)
