#ifdef _WIN32
#include "windows.h"
#endif

#include "Application.h"
#include "Logger.h"
#include <stdlib.h>

extern xse::Application* xse::CreateApplication(int argc, char **argv);

int main(int argc, char* argv[]) {
    xse::Application* app = xse::CreateApplication(argc, argv);
    if (!app) return -1;

    xse::Logger::Initialize();

    app->Initialize();
    app->Terminate();

    xse::Logger::Terminate();
    delete app;
    return 0;
}

#ifdef _WIN32
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow) {
    return main(__argc, __argv);
}
#endif