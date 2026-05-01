#include "runtime.hpp"
#include <iostream>
#include <fstream>
#include <X11/Xutil.h>
#include <cstring>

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

void Runtime::drawRect(int x, int y, int w, int h, uint32_t color, int radius) {
    if (radius <= 0) {
        for (int dy = 0; dy < h; ++dy) {
            for (int dx = 0; dx < w; ++dx) {
                setPixel(x + dx, y + dy, color);
            }
        }
        return;
    }

    // Dibujar rectangulo con bordes redondeados
    for (int dy = 0; dy < h; ++dy) {
        for (int dx = 0; dx < w; ++dx) {
            bool inCorner = false;
            // Esquina superior izquierda
            if (dx < radius && dy < radius) {
                if ((radius-dx)*(radius-dx) + (radius-dy)*(radius-dy) > radius*radius) inCorner = true;
            }
            // Esquina superior derecha
            else if (dx >= w - radius && dy < radius) {
                int dxx = dx - (w - radius - 1);
                if ((radius-dxx)*(radius-dxx) + (radius-dy)*(radius-dy) > radius*radius) inCorner = true;
            }
            // Esquina inferior izquierda
            else if (dx < radius && dy >= h - radius) {
                int dyy = dy - (h - radius - 1);
                if ((radius-dx)*(radius-dx) + (radius-dyy)*(radius-dyy) > radius*radius) inCorner = true;
            }
            // Esquina inferior derecha
            else if (dx >= w - radius && dy >= h - radius) {
                int dxx = dx - (w - radius - 1);
                int dyy = dy - (h - radius - 1);
                if ((radius-dxx)*(radius-dxx) + (radius-dyy)*(radius-dyy) > radius*radius) inCorner = true;
            }

            if (!inCorner) {
                setPixel(x + dx, y + dy, color);
            }
        }
    }
}

void Runtime::drawImage(int x, int y, int w, int h, const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return;

    unsigned char header[54];
    f.read((char*)header, 54);

    if (header[0] != 'B' || header[1] != 'M') return; // Solo BMP

    int imgW = *(int*)&header[18];
    int imgH = *(int*)&header[22];
    int bpp = *(short*)&header[28];

    if (bpp != 24) return; // Solo 24-bit por ahora

    int rowSize = (imgW * 3 + 3) & ~3;
    std::vector<unsigned char> data(rowSize * imgH);
    f.read((char*)data.data(), data.size());

    for (int dy = 0; dy < h; ++dy) {
        for (int dx = 0; dx < w; ++dx) {
            int srcX = dx * imgW / w;
            int srcY = dy * imgH / h;

            // BMP se guarda de abajo hacia arriba
            int offset = (imgH - 1 - srcY) * rowSize + srcX * 3;
            uint32_t b = data[offset];
            uint32_t g = data[offset + 1];
            uint32_t r = data[offset + 2];
            uint32_t color = (r << 16) | (g << 8) | b;

            setPixel(x + dx, y + dy, color);
        }
    }
}

static unsigned char font8x8_basic[128][8];

void initFont() {
    static bool init = false;
    if (init) return;
    memset(font8x8_basic, 0, sizeof(font8x8_basic));

    font8x8_basic['A'][0] = 0x18; font8x8_basic['A'][1] = 0x3C; font8x8_basic['A'][2] = 0x66; font8x8_basic['A'][3] = 0x7E;
    font8x8_basic['A'][4] = 0x66; font8x8_basic['A'][5] = 0x66; font8x8_basic['A'][6] = 0x66;

    font8x8_basic['H'][0] = 0x66; font8x8_basic['H'][1] = 0x66; font8x8_basic['H'][2] = 0x66; font8x8_basic['H'][3] = 0x7E;
    font8x8_basic['H'][4] = 0x66; font8x8_basic['H'][5] = 0x66; font8x8_basic['H'][6] = 0x66;

    font8x8_basic['O'][0] = 0x3C; font8x8_basic['O'][1] = 0x66; font8x8_basic['O'][2] = 0x66; font8x8_basic['O'][3] = 0x66;
    font8x8_basic['O'][4] = 0x66; font8x8_basic['O'][5] = 0x66; font8x8_basic['O'][6] = 0x3C;

    font8x8_basic['L'][0] = 0x60; font8x8_basic['L'][1] = 0x60; font8x8_basic['L'][2] = 0x60; font8x8_basic['L'][3] = 0x60;
    font8x8_basic['L'][4] = 0x60; font8x8_basic['L'][5] = 0x60; font8x8_basic['L'][6] = 0x7E;

    font8x8_basic['P'][0] = 0x7C; font8x8_basic['P'][1] = 0x66; font8x8_basic['P'][2] = 0x66; font8x8_basic['P'][3] = 0x7C;
    font8x8_basic['P'][4] = 0x60; font8x8_basic['P'][5] = 0x60; font8x8_basic['P'][6] = 0x60;

    font8x8_basic['C'][0] = 0x3C; font8x8_basic['C'][1] = 0x66; font8x8_basic['C'][2] = 0x60; font8x8_basic['C'][3] = 0x60;
    font8x8_basic['C'][4] = 0x60; font8x8_basic['C'][5] = 0x66; font8x8_basic['C'][6] = 0x3C;

    font8x8_basic['U'][0] = 0x66; font8x8_basic['U'][1] = 0x66; font8x8_basic['U'][2] = 0x66; font8x8_basic['U'][3] = 0x66;
    font8x8_basic['U'][4] = 0x66; font8x8_basic['U'][5] = 0x66; font8x8_basic['U'][6] = 0x3C;

    font8x8_basic['I'][0] = 0x3C; font8x8_basic['I'][1] = 0x18; font8x8_basic['I'][2] = 0x18; font8x8_basic['I'][3] = 0x18;
    font8x8_basic['I'][4] = 0x18; font8x8_basic['I'][5] = 0x18; font8x8_basic['I'][6] = 0x3C;

    font8x8_basic['!'][0] = 0x18; font8x8_basic['!'][1] = 0x18; font8x8_basic['!'][2] = 0x18; font8x8_basic['!'][3] = 0x18;
    font8x8_basic['!'][6] = 0x18;

    init = true;
}

void Runtime::drawChar(int x, int y, char c, uint32_t color) {
    initFont();
    if (c < 0 || c >= 128) return;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (font8x8_basic[(int)c][i] & (1 << j)) {
                setPixel(x + j, y + i, color);
            }
        }
    }
}

void Runtime::drawString(int x, int y, const std::string& str, uint32_t color) {
    int curX = x;
    for (char c : str) {
        drawChar(curX, y, toupper(c), color);
        curX += 8;
    }
}

void Runtime::update() {
    XImage* image = XCreateImage(display, DefaultVisual(display, screen), DefaultDepth(display, screen),
                                 ZPixmap, 0, (char*)buffer.data(), width, height, 32, 0);
    if (image) {
        XPutImage(display, window, gc, image, 0, 0, 0, 0, width, height);
        image->data = NULL;
        XDestroyImage(image);
    }
}

void Runtime::run() {
    XEvent event;
    bool running = true;
    while (running) {
        while (XPending(display)) {
            XNextEvent(display, &event);
            if (event.type == KeyPress) {}
            if (event.type == ButtonPress) {
                mouse.pressed = true;
                if (objects) {
                    for (auto it = objects->rbegin(); it != objects->rend(); ++it) {
                        auto& obj = *it;
                        if (event.xbutton.x >= obj->x && event.xbutton.x <= obj->x + obj->w &&
                            event.xbutton.y >= obj->y && event.xbutton.y <= obj->y + obj->h) {

                            bool isDraggable = false;
                            for (auto& prop : obj->properties) {
                                if ((prop.name == "draggable" || prop.name == "arrastrable") && (prop.value == "yes" || prop.value == "si")) {
                                    isDraggable = true;
                                    break;
                                }
                            }

                            if (isDraggable) {
                                draggedObject = obj;
                                dragOffsetX = event.xbutton.x - obj->x;
                                dragOffsetY = event.xbutton.y - obj->y;
                                break;
                            }

                            // Feedback visual de clic (simple consola por ahora)
                            std::cout << "ACTION: Clicked on " << obj->name << std::endl;
                        }
                    }
                }
                std::cout << "DEBUG: Evento Click detectado en (" << event.xbutton.x << "," << event.xbutton.y << ")" << std::endl;
            }
            if (event.type == ButtonRelease) {
                mouse.pressed = false;
                draggedObject = nullptr;
            }
            if (event.type == MotionNotify) {
                mouse.x = event.xmotion.x;
                mouse.y = event.xmotion.y;
                if (draggedObject) {
                    draggedObject->x = mouse.x - dragOffsetX;
                    draggedObject->y = mouse.y - dragOffsetY;
                }
            }
            if (event.type == Expose) update();
            if (event.type == ClientMessage) {
                 running = false;
            }
        }
        update();
    }
}
