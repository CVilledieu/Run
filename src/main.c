#include "gui/gui.h"

int main(void){
    GCtx gctx = gui_init();
    // Initialize APP
    // Render APP in GUI
    gui_render(&gctx);
    // Cleanup and exit

}

