#include <app/run.h>
#include <greeter/Greeter.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/spdlog.h>

#include <iostream>

int run_app(int /*argc*/, char* /*argv*/[]) {
    // drop_all() lets a second call in the same process (and a second test)
    // create the file logger again after spdlog::shutdown().
    spdlog::drop_all();
    auto logger = spdlog::basic_logger_mt("app_logger", "app_log.txt");
    spdlog::set_default_logger(logger);
    spdlog::info("App starting up");
    spdlog::info(get_greeting());
    logger->flush();

    Greeter greeter;
    std::cout << "Hello world\n";
    std::cout << greeter.greet() << '\n';
    std::cout << get_greeting() << '\n';

    spdlog::shutdown();
    return 0;
}
