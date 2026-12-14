#include "Engine/Window.h"
#include "Renderer/Shader.h"
#include <iostream>

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);
    if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
}

int main() {
    Window windowObj(800, 600, "My Game");
    GLFWwindow* window = windowObj.getWindow();


    Shader ourShader("assets/shaders/shader.vs", "assets/shaders/shader.fs");


    float vertices[] = {
        // positions      // colors
        0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, // bottom right
        -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, // bottom left
        0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f // top
    };

    unsigned int indices[] = { // note that we start from 0!
        0, 1, 2, // first triangle
    };

    // Create VBO
    unsigned int VBO;
    glGenBuffers(1, &VBO);

    // Create VAO
    unsigned int VAO;
    glGenVertexArrays(1, &VAO);

    // Create EBO
    unsigned int EBO;
    glGenBuffers(1, &EBO);


    // Bind VAO -> Must be done before binding VBO
    glBindVertexArray(VAO);


    // Bind VBO
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Bind EBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);


    /*
    • The first parameter specifies which vertex attribute we want to configure. Remember that we
    specified the location of the position vertex attribute in the vertex shader with layout
    (location = 0). This sets the location of the vertex attribute to 0 and since we want to
    pass data to this vertex attribute, we pass in 0.
    • The next argument specifies the size of the vertex attribute. The vertex attribute is a vec3 so
    it is composed of 3 values.
    • The third argument specifies the type of the data which is GL_FLOAT (a vec* in GLSL
    consists of floating point values).
    • The next argument specifies if we want the data to be normalized. If we’re inputting integer
    data types (int, byte) and we’ve set this to GL_TRUE, the integer data is normalized to 0 (or
    -1 for signed data) and 1 when converted to float. This is not relevant for us so we’ll leave
    this at GL_FALSE.
    • The fifth argument is known as the stride and tells us the space between consecutive vertex
    attributes. Since the next set of position data is located exactly 3 times the size of a float
    away we specify that value as the stride. Note that since we know that the array is tightly
    packed (there is no space between the next vertex attribute value) we could’ve also specified
    the stride as 0 to let OpenGL determine the stride (this only works when values are tightly
    packed). Whenever we have more vertex attributes we have to carefully define the spacing
    between each vertex attribute but we’ll get to see more examples of that later on.
    • The last parameter is of type void* and thus requires that weird cast. This is the offset of
    where the position data begins in the buffer. Since the position data is at the start of the data
    array this value is just 0. We will explore this parameter in more detail later on
    */


    // Adding Atributes Pointer
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3* sizeof(float)));
    glEnableVertexAttribArray(1);

    
    while (!glfwWindowShouldClose(window)) {
        processInput(window);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Uses Program
        ourShader.use();
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        // Unbind
        glBindVertexArray(0);




        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    return 0;
}