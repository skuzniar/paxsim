#include "TXSE/SEEDTest.h"

#include "PaxSim/Core/Streamlog.h"
#include <unistd.h>

namespace PaxSim::Core {
Logstream log(std::clog);
}

namespace {
void
usage(const char* program)
{
    std::cerr << "Usage: " << program << " [-h: help] -t test" << '\n';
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

    std::string type;
    int         c = 0;
    while ((c = getopt(argc, argv, "t:h")) != -1) {
        switch (c) {
            case 't':
                type = optarg;
                break;
            case 'h':
                usage(argv[0]);
                return 0;
            default:
                usage(argv[0]);
                return 1;
        }
    }

    /*
    try {
        if (type == "TXSE") {
            TXSE::SEED::test();
        }

    } catch (const std::exception& e) {
        std::cerr << "Application failure: " << e.what() << '.' << '\n';
    }
    */

    return 0;
}
