# One test executable per component, so library tests do not link the app
# and app tests do not need to recompile the library's private sources.
add_subdirectory(greeter)
add_subdirectory(app)
