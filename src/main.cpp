#include "display/program_window.hpp"

#include "log/log.h"
#include "spdlog/spdlog.h"

int main() {
    // Create the game window with the specified size and title
    Log::init();
    LOG_ERROR("Starting application...");
    ProgramWindow pw = ProgramWindow{ 1920, 1080, "OpenGL Application" };
    return pw.Run();
}
