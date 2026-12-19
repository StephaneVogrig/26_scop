/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loaderGL.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 15:32:04 by svogrig           #+#    #+#             */
/*   Updated: 2026/12/19 13:23:36 by svogrig          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <stdexcept>
#include <string>
#include "loaderGL.hpp"

template <typename T>
static void loadGL(T& pfn, const char* glName)
{
    pfn = reinterpret_cast<T>(glfwGetProcAddress(glName));
    if (pfn == nullptr)
    {
        throw std::runtime_error(std::string(glName) + " load failed!");
    }
}

void loadGLextensions()
{
    loadGL(pfnglGenBuffers, "glGenBuffers");
    loadGL(pfnglBindBuffer, "glBindBuffer");
    loadGL(pfnglBufferData, "glBufferData");
    loadGL(pfnglCreateShader, "glCreateShader");
    loadGL(pfnglShaderSource, "glShaderSource");
    loadGL(pfnglCompileShader, "glCompileShader");
    loadGL(pfnglGetShaderiv, "glGetShaderiv");
    loadGL(pfnglGetShaderInfoLog, "glGetShaderInfoLog");
    loadGL(pfnglCreateProgram, "glCreateProgram");
    loadGL(pfnglAttachShader, "glAttachShader");
    loadGL(pfnglDetachShader, "glDetachShader");
    loadGL(pfnglLinkProgram, "glLinkProgram");
    loadGL(pfnglGetProgramiv, "glGetProgramiv");
    loadGL(pfnglGetProgramInfoLog, "glGetProgramInfoLog");
    loadGL(pfnglDeleteShader, "glDeleteShader");
    loadGL(pfnglUseProgram, "glUseProgram");
    loadGL(pfnglVertexAttribPointer, "glVertexAttribPointer");
    loadGL(pfnglEnableVertexAttribArray, "glEnableVertexAttribArray");
    loadGL(pfnglGenVertexArrays, "glGenVertexArrays");
    loadGL(pfnglBindVertexArray, "glBindVertexArray");
    loadGL(pfnglDeleteVertexArrays, "glDeleteVertexArrays");
    loadGL(pfnglDeleteBuffers, "glDeleteBuffers");
    loadGL(pfnglDeleteProgram, "glDeleteProgram");
    loadGL(pfnglGetUniformLocation, "glGetUniformLocation");
    loadGL(pfnglUniform1i, "glUniform1i");
    loadGL(pfnglUniform1f, "glUniform1f");
    loadGL(pfnglUniform4f, "glUniform4f");
    loadGL(pfnglUniform3fv, "glUniform3fv");
    loadGL(pfnglUniform4fv, "glUniform4fv");
    loadGL(pfnglGenerateMipmap, "glGenerateMipmap");
    loadGL(pfnglUniformMatrix4fv, "glUniformMatrix4fv");
}
