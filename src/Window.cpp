/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Window.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 16:23:18 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/20 19:44:05 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdexcept>
#include "Window.hpp"

Window::Window(GlfwContext&, Input& input, int width, int height, const char* title)
    : _input(input)
{
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    _window = glfwCreateWindow(width, height, title, NULL, NULL);
    if (_window == nullptr)
    {
        throw std::runtime_error("Failed to open GLFW window!");
    }
    glfwMakeContextCurrent(_window);
    glfwSetFramebufferSizeCallback(_window, framebufferSizeCallback);
    glfwSetWindowUserPointer(_window, this);
    glfwSetKeyCallback(_window, keyCallback);
    glfwSetWindowFocusCallback(_window, focusCallback);
    glfwSetCursorPosCallback(_window, mouseCallback);
    glfwSetMouseButtonCallback(_window, mouseButtonCallback);
    glfwSetScrollCallback(_window, scrollCallback);
    glfwSetInputMode(_window, GLFW_CURSOR,  GLFW_CURSOR_DISABLED);
}

Window::~Window()
{
    glfwDestroyWindow(_window);
}

bool Window::shouldClose() const
{
    return glfwWindowShouldClose(_window) != 0;
}

void Window::swapBuffers()
{
    glfwSwapBuffers(_window);
}

void Window::pollEvents()
{
    glfwPollEvents();
}

void Window::requestClose()
{
    glfwSetWindowShouldClose(_window, GLFW_TRUE);
}

void Window::switchCursorCapture()
{
    const int newMode = isCursorCaptured() ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED;
    glfwSetInputMode(_window, GLFW_CURSOR, newMode);
    _input.resetMousePosition();
}

bool Window::isCursorCaptured() const
{
    return glfwGetInputMode(_window, GLFW_CURSOR) == GLFW_CURSOR_DISABLED;
}

// -------------------- callback functions -------------------------

void Window::framebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    (void)window;
    glViewport(0, 0, width, height);
}

void Window::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    (void)scancode;
    (void)mods;
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (self != nullptr)
    {
        self->_input.onKeyEvent(key, action);
    }
}

void Window::focusCallback(GLFWwindow* window, int focused)
{
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if ((self != nullptr) && (!focused))
    {
        auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
        self->_input.reset();
    }
}

void Window::mouseCallback(GLFWwindow* window, double xpos, double ypos)
{
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (self != nullptr)
    {
        self->_input.onMouseMove(xpos, ypos);
    }
}

void Window::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
    (void)mods;
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (self != nullptr)
    {
        self->_input.onMouseButton(button, action);
    }
}

void Window::scrollCallback(GLFWwindow* window, double xoffset, double yoffset)
{
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (self != nullptr)
    {
        self->_input.onMouseScroll(xoffset, yoffset);
    }
}
