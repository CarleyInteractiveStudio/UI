#ifndef RUNTIME_HPP
#define RUNTIME_HPP

#include <X11/Xlib.h>
#include <vector>
#include <cstdint>

class Runtime {
public:
    Runtime(int width, int height);
    ~Runtime();

    void run();
    void setPixel(int x, int y, uint32_t color);
    void fill(uint32_t color);

private:
    Display* display;
    Window window;
    int screen;
    GC gc;
    int width, height;
    std::vector<uint32_t> buffer;

    void update();
};

#endif
