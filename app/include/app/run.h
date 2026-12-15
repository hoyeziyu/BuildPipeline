#pragma once

// Testable application entry. GreeterApp's main() only forwards to this,
// which is the pattern from the "testing executables" lesson: an executable
// cannot be linked into a test, but a library can.
int run_app(int argc, char* argv[]);
