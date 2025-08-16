// Elements are the core parts of the gui system.
// List of elements:
//  Frame
//  Panel
//  Container

// Frames build into Panels, Panels are then built into Containers
// Containers are then used to create Buttons and other elements.


#include <stdlib.h>
#include "gui.h"


Container *container_create(Container *parent) {
    Container *container = (Container *)malloc(sizeof(Container));
    if (parent == NULL) {
        container->parent = NULL;
    } else {
        container->parent = parent;
    }
    return container;
}

void draw_frame(Frame *frame) {
    glBindVertexArray(frame->vao);
    glDrawElements(GL_TRIANGLES, frame->size, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);

}

static unsigned int bind_square_vao(){

    float Square_Vertices[] = {
        -0.5f, -0.5f, 0.0f,
        0.5f, -0.5f, 0.0f,
        0.5f,  0.5f, 0.0f,
        -0.5f,  0.5f, 0.0f,
    };
    unsigned int Square_Indices[] = {
        0, 1, 2,2, 3, 0
    };

    unsigned int VBO, EBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(Square_Vertices), Square_Vertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(Square_Indices), Square_Indices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    return VAO;
}


Frame Frame_create(){
    Frame new;
    new.vao = bind_square_vao();

}


const char *vert_shader_source = "#version 330 core \n"
"layout (location = 0) in vec3 aPos; \n"
"uniform mat4 view;\n"
"uniform mat4 model;\n"
"void main() {\n"
    "gl_Position = view * model * vec4(aPos, 1.0);\n"
"}\n";

const char *frag_shader_source = "#version 330 core \n"
"out vec4 FragColor;\n"
"uniform vec4 color;\n"
"void main() {\n"
    "FragColor = color;\n"
"}\n";