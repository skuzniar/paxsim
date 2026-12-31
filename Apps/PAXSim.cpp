#include "Common/Config.h"

#include "FIX/FIX42Server.h"
#include "OUCH/OUCH50Server.h"
#include "EQX/BTIServer.h"
#include "BOE/BOE2EQTServer.h"
#include "BOE/BOE3EQTServer.h"

#include "PaxSim/Core/IOContext.h"
#include "PaxSim/Core/Streamlog.h"
#include <filesystem>
#include <unistd.h>

namespace PaxSim::Core {
Logstream log(std::clog);
}

namespace {
void
usage(const char* program)
{
    std::cerr << "Usage: " << program << " [-h: help] -c config" << '\n';
}
} // namespace

using namespace PaxSim;

int
main(int argc, char* argv[])
{
    if (argc < 2) {
        usage(argv[0]);
        return 1;
    }

    std::filesystem::path cfgfile;

    int c = 0;
    while ((c = getopt(argc, argv, "c:h")) != -1) {
        switch (c) {
            case 'c':
                cfgfile = optarg;
                break;
            case 'h':
                usage(argv[0]);
                return 0;
            default:
                usage(argv[0]);
                return 1;
        }
    }

    try {
        // Create configuration object by parsing the file
        Common::Config config(cfgfile);

        if (const std::string& level = static_cast<std::string>(config["Application.Log.Level"]); !level.empty()) {
            switch (std::tolower(level[0])) {
                case 't':
                    Core::log << Core::threshold::trace;
                    break;
                case 'd':
                    Core::log << Core::threshold::debug;
                    break;
                case 'i':
                default:
                    Core::log << Core::threshold::info;
                    break;
                case 'w':
                    Core::log << Core::threshold::warning;
                    break;
                case 'e':
                    Core::log << Core::threshold::error;
                    break;
                case 'f':
                    Core::log << Core::threshold::fatal;
                    break;
            }
        }

        // Redirect log if needed
        if (auto [ind, file] = config("Application.Log.File"); ind) {
            auto f = static_cast<std::string>(file);
            Core::log << Core::level::info << "Redirecting log output to: " << f << '\n';
            Core::log.is(f);
        }

        Core::IOContext iocontext;

        // Select the type of server to run
        const std::string& type = static_cast<std::string>(config["Application.Type"]);

        if (type == "FIX42") {
            FIX::FIX42::run(config, iocontext);
        } else if (type == "OUCH50") {
            OUCH::OUCH50::run(config, iocontext);
        } else if (type == "EQXBTI") {
            EQX::BTI::run(config, iocontext);
        } else if (type == "BOE2EQT") {
            boe::boe2::run(config, iocontext);
        } else if (type == "BOE3EQT") {
            boe::boe3::eqt::run(config, iocontext);
        } else {
            std::cerr << "Unknown 'Application.Type' property: " << type << '\n';
            return -1;
        }

    } catch (const std::exception& e) {
        std::cerr << "Application failure: " << e.what() << '.' << '\n';
    }

    return 0;
}
