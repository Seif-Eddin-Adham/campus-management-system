#pragma once

class Campus;

// Serves the web UI from the web/ folder and a JSON API over the campus.
// Blocks until the server stops. Returns a non-zero exit code on failure.
int runWebServer(Campus& campus, bool openBrowser);
