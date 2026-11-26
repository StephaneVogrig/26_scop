/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 18:19:16 by svogrig           #+#    #+#             */
/*   Updated: 2026/11/26 16:14:04 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cstdlib>
#include <iostream>
#include "GlfwContext.hpp"
#include "Window.hpp"
#include "loaderGL.hpp"
#include "Program.hpp"
#include "Shader.hpp"

#define FG_RED      "\033[31m"
#define FG_DEFAULT  "\033[39m"

void processInput(Window& window, Input& input)
{
    if (input.isKeyDown(GLFW_KEY_ESCAPE))
    {
        window.requestClose();
    }
}

int main(void)
{
    std::cout << "Scop start" << std::endl;

    try
    {
        GlfwContext glfw;
        Input input;
        Window window(glfw, input, 1024, 768, "scop");
        loadGLextensions();

        // vertex input
        float vertices[] = {
            -0.5f, -0.5f, 0.0f,
            0.5f, -0.5f, 0.0f,
            0.0f,  0.5f, 0.0f
        };
        unsigned int VBO;
        glGenBuffers(1, &VBO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);

        Program program("shaders/vertexShader.vert", "shaders/fragmentShader.frag");
        program.use();

        // vertex array object
        unsigned int VAO;
        glGenVertexArrays(1, &VAO);
        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        while (!window.shouldClose())
        {
            processInput(window, input);
            glClearColor(0.3f, 0.3f, 0.3f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            glDrawArrays(GL_TRIANGLES, 0, 3);

            window.swapBuffers();
            window.pollEvents();
            input.endFrame();
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << FG_RED << e.what() << FG_DEFAULT << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
