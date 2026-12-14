#include <string>

#include "Campus.hpp"
#include "ConsoleDemo.hpp"
#include "WebServer.hpp"

using namespace std;

// No arguments: start the web UI.
// --demo:        run the report's test scenarios in the console.
// --no-browser:  start the web UI without opening a browser window.
int main(int argc, char* argv[]) {
    bool openBrowser = true;

    for (int i = 1; i < argc; ++i) {
        string argument = argv[i];

        if (argument == "--demo") {
            runConsoleDemo();
            return 0;
        }

        if (argument == "--no-browser") {
            openBrowser = false;
        }
    }

    Campus campus;
    return runWebServer(campus, openBrowser);
}
