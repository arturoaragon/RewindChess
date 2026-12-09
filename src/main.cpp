#include "ui/App.cpp"

#include <exception>

void showStartupError(const char* message);

using namespace std;

int main() {
    try {
        App app;
        return app.run();
    } catch (const exception &error) {
        showStartupError(error.what());
        return 1;
    }
}
