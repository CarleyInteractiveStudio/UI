#ifndef RUNTIME_HPP
#define RUNTIME_HPP

#include <X11/Xlib.h>
#include <vector>
#include <cstdint>
#include <string>
#include <memory>
#include "parser.hpp"

class Runtime {
public:
    Runtime(int width, int height);
    ~Runtime();

    void run();
    void setPixel(int x, int y, uint32_t color);
    void fill(uint32_t color);
    void drawRect(int x, int y, int w, int h, uint32_t color, int radius = 0);
    void drawImage(int x, int y, int w, int h, const std::string& path);
    void drawChar(int x, int y, char c, uint32_t color);
    void drawString(int x, int y, const std::string& str, uint32_t color);

    struct MouseState {
        int x, y;
        bool pressed;
    };
    MouseState getMouseState() const { return mouse; }

    // Permitir al runtime conocer los objetos para interactuar
    void setObjects(std::vector<std::shared_ptr<UIObject>>* objs) { objects = objs; }

private:
    MouseState mouse = {0, 0, false};
    std::vector<std::shared_ptr<UIObject>>* objects = nullptr;
    std::shared_ptr<UIObject> draggedObject = nullptr;
    int dragOffsetX = 0, dragOffsetY = 0;

    Display* display;
    Window window;
    int screen;
    GC gc;
    int width, height;
    std::vector<uint32_t> buffer;

    void update();
};

#endif
