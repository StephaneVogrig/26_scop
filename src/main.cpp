/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 18:19:16 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/06 23:38:47 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cstdlib>
#include <iostream>
#include <vector>
#include "GlfwContext.hpp"
#include "Window.hpp"
#include "Input.hpp"
#include "loaderGL.hpp"
#include "Program.hpp"
#include "Shader.hpp"
#include "VAO.hpp"
#include "VBO.hpp"

#define FG_RED      "\033[31m"
#define FG_DEFAULT  "\033[39m"

GLenum render_mode = GL_FILL;

void processInput(Window& window, const Input& input)
{
    if (input.isKeyPressed(GLFW_KEY_ESCAPE))
    {
        window.requestClose();
    }
    if (input.isKeyPressed(GLFW_KEY_F))
    {
        render_mode = (render_mode == GL_LINE) ? GL_FILL : GL_LINE;
        glPolygonMode(GL_FRONT_AND_BACK, render_mode);
    }
}

int main()
{
    std::cout << "Scop start" << std::endl;

    try
    {
        GlfwContext glfw;
        Input input;
        Window window(glfw, input, 1024, 768, "scop");
        loadGLextensions();

        // vertex input
        std::vector<float> vertices = {
            -0.5f, -0.5f, 0.0f,
            0.5f, -0.5f, 0.0f,
            0.0f,  0.5f, 0.0f
        };

        Program program("shaders/vertexShader.vert", "shaders/fragmentShader.frag");
        program.use();

        VAO vao;
        VBO vbo;

        vao.bind();
        vbo.bind();
        vbo.upload(vertices);
        vao.addAttribute(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float));

        glClearColor(0.3f, 0.3f, 0.3f, 1.0f);
        while (!window.shouldClose())
        {
            window.pollEvents();
            processInput(window, input);
            glClear(GL_COLOR_BUFFER_BIT);

            vao.bind();
            glDrawArrays(GL_TRIANGLES, 0, 3);

            window.swapBuffers();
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
