#include "core/Application.h"

int main(int, char **) {
    Core::Application app;
    if (!app.Init())
        return 1;
    return app.Run();
}
