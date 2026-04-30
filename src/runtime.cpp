#include "runtime.hpp"
#include <iostream>
#include <X11/Xutil.h>

Runtime::Runtime(int w, int h) : width(w), height(h) {
    display = XOpenDisplay(NULL);
    if (display == NULL) {
        std::cerr << "No se pudo abrir el display de X11" << std::endl;
        exit(1);
    }

    screen = DefaultScreen(display);
    window = XCreateSimpleWindow(display, RootWindow(display, screen), 10, 10, width, height, 1,
                                 BlackPixel(display, screen), WhitePixel(display, screen));

    XSelectInput(display, window, ExposureMask | KeyPressMask | ButtonPressMask | ButtonReleaseMask | PointerMotionMask);
    XMapWindow(display, window);
    gc = DefaultGC(display, screen);

    buffer.resize(width * height, 0xFFFFFFFF);
}

Runtime::~Runtime() {
    XCloseDisplay(display);
}

void Runtime::setPixel(int x, int y, uint32_t color) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        buffer[y * width + x] = color;
    }
}

void Runtime::fill(uint32_t color) {
    for (auto& p : buffer) p = color;
}

void Runtime::update() {
    XImage* image = XCreateImage(display, DefaultVisual(display, screen), DefaultDepth(display, screen),
                                 ZPixmap, 0, (char*)buffer.data(), width, height, 32, 0);
    if (image) {
        XPutImage(display, window, gc, image, 0, 0, 0, 0, width, height);
        image->data = NULL; // Evitar que XDestroyImage libere nuestro vector
        XDestroyImage(image);
    }
}

void Runtime::run() {
    XEvent event;
    bool running = true;
    while (running) {
        while (XPending(display)) {
            XNextEvent(display, &event);
            if (event.type == KeyPress) {
                // Podriamos salir con una tecla especifica
                // running = false;
            }
            if (event.type == ButtonPress) {
                mouse.pressed = true;
                // Emitir evento de clic para que el main pueda manejarlo
                // Por ahora, solo imprimimos, pero la estructura esta lista
                std::cout << "DEBUG: Evento Click detectado en (" << event.xbutton.x << "," << event.xbutton.y << ")" << std::endl;
            }
            if (event.type == ButtonRelease) {
                mouse.pressed = false;
            }
            if (event.type == MotionNotify) {
                mouse.x = event.xmotion.x;
                mouse.y = event.xmotion.y;
            }
            if (event.type == Expose) update();

            // Permitir cerrar la ventana
            if (event.type == ClientMessage) {
                 running = false;
            }
        }
        update();
    }
}
