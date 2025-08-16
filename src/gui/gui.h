#ifndef GUI_H
#define GUI_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>

typedef struct Frame {
    unsigned int vao;
    unsigned int size;
    unsigned int shaderId;
} Frame;

typedef struct Panel {
    int id;
    float *matrix;
    float *color;
    Frame *frame;
} Panel;

typedef struct Container {
    int id;
    unsigned int child_count;
    float *matrix;
    Panel **children;
    Container *parent;
} Container;

typedef struct Gctx {
    unsigned int shaderId;
    Panel **panels;
    GLFWwindow *Wnd;
} GCtx;

GCtx gui_init();

void gui_render(GCtx *ctx);

#endif